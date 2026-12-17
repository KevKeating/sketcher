import { expect, test } from '@playwright/test';
import { Sketcher } from './sketcher/wrappers/sketcher.js';
import {
  activateAction,
  clickItem,
  clickWidget,
  focusCanvas,
  getCanvasCenter,
  getExportedSmiles,
  hideMouseMarker,
  scene,
  setClipboardText,
  waitAtoms,
  waitForSketcherReady,
} from './e2e_helpers.js';

test.beforeEach(async ({ page }) => {
  await waitForSketcherReady(page);
});

test.describe('Drawing', () => {
  test('click on empty canvas places a carbon atom', async ({ page }) => {
    const center = await getCanvasCenter(page);

    await page.mouse.click(center.x, center.y);

    await expect.poll(() => getExportedSmiles(page), { timeout: 5000 }).toBe('C');
  });

  // Each element shortcut gets its own test with a fresh page to avoid
  // interference from programmatic clears, which can leave the sketcher
  // in a transient state that ignores subsequent mouse clicks.
  for (const { key, smiles: expected } of [
    { key: 'N', smiles: 'N' },
    { key: 'O', smiles: 'O' },
    { key: 'S', smiles: 'S' },
  ]) {
    test(`keyboard shortcut "${key}" places ${expected}`, async ({ page }) => {
      const center = await getCanvasCenter(page);

      await focusCanvas(page);
      await page.keyboard.press(key);
      await page.mouse.click(center.x, center.y);

      await expect.poll(() => getExportedSmiles(page), { timeout: 5000 }).toBe(expected);
    });
  }

  test('click-drag draws a bond', async ({ page }) => {
    const center = await getCanvasCenter(page);
    const dragDistance = 100;

    await page.mouse.move(center.x, center.y);
    await page.mouse.down();
    await page.mouse.move(center.x + dragDistance, center.y, { steps: 10 });
    await page.mouse.up();

    await expect.poll(() => getExportedSmiles(page), { timeout: 5000 }).toBe('CC');
  });

  test('SKETCH-2948: a fourth bond on a pasted stereocenter shows no valence error', async ({
    page,
  }) => {
    const sk = new Sketcher(page);
    await setClipboardText(page, 'O=C(O)[C@@H]1CCCN1');
    await sk.more_actions_menu('paste');
    const stereocenter = 3;
    const atoms = await waitAtoms(page, 8);
    expect(atoms[stereocenter].chiralityText).toBeTruthy();
    await clickWidget(page, 'single_bond_btn');

    // Toggling Valence Errors should change the rendered atom only when it
    // has a warning. A fifth bond provides a positive control on the same atom.
    async function addBondAndCheckWarning(newAtomIndex, expectWarning) {
      await clickItem(page, 'atom', stereocenter);
      const updated = await waitAtoms(page, newAtomIndex + 1);
      expect((await scene(page)).connectors).toContainEqual(
        expect.objectContaining({ start: stereocenter, end: newAtomIndex }),
      );
      await page.mouse.move(0, 0);
      await hideMouseMarker(page);
      const { x, y, width, height } = updated[stereocenter];
      const clip = { x, y, width, height };
      await activateAction(page, 'Valence Errors');
      const hidden = await page.screenshot({ clip });
      await activateAction(page, 'Valence Errors');
      const shown = await page.screenshot({ clip });
      expect(!hidden.equals(shown), `valence warning after adding atom ${newAtomIndex}`).toBe(
        expectWarning,
      );
    }

    await addBondAndCheckWarning(8, false);
    await addBondAndCheckWarning(9, true);
  });

  test('draw bond screenshot', async ({ page }) => {
    const center = await getCanvasCenter(page);

    await page.mouse.move(center.x, center.y);
    await page.mouse.down();
    await page.mouse.move(center.x + 100, center.y, { steps: 10 });
    await page.mouse.up();

    await expect.poll(() => getExportedSmiles(page), { timeout: 5000 }).toBe('CC');

    // Move the mouse away so the cursor doesn't affect the screenshot
    await page.mouse.move(0, 0);

    const canvas = page.locator('#screen canvas');
    await expect(canvas).toHaveScreenshot('e2e-draw-bond.png');
  });
});
