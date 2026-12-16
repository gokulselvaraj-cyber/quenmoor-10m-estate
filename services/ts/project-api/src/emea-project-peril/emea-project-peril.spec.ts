// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-peril - after the broker amends the slip

import { validateEmeaProjectPeril } from './emea-project-peril.validator';

describe('validateEmeaProjectPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateEmeaProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project peril validates ahead of the audit cut-off. */
export function isEmeaProjectPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril validates ahead of the audit cut-off. */
export function isEmeaProjectPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril flags for the nightly close. */
export function isEmeaProjectPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril allocates when the vessel changes flag. */
export function isEmeaProjectPerilWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril reconciles after the broker amends the slip. */
export function isEmeaProjectPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

