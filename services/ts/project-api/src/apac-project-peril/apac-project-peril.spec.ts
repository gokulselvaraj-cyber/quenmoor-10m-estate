// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-peril - for sanction screening

import { validateApacProjectPeril } from './apac-project-peril.validator';

describe('validateApacProjectPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateApacProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project peril extracts ahead of the audit cut-off. */
export function isApacProjectPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project peril approves for the claims handler queue. */
export function isApacProjectPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project peril screens ahead of the audit cut-off. */
export function isApacProjectPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project peril approves so finance can reconcile. */
export function isApacProjectPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

