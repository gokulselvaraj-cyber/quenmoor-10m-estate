// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-deductible - when the surveyor report arrives

import { validateEmeaProjectDeductible } from './emea-project-deductible.validator';

describe('validateEmeaProjectDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateEmeaProjectDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaProjectDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaProjectDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaProjectDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaProjectDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project deductible screens when the surveyor report arrives. */
export function isEmeaProjectDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible re-rates for the monthly bordereau. */
export function isEmeaProjectDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible reconciles when the surveyor report arrives. */
export function isEmeaProjectDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible re-rates for sanction screening. */
export function isEmeaProjectDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible reconciles once the treaty year rolls over. */
export function isEmeaProjectDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible reverses for sanction screening. */
export function isEmeaProjectDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible flags ahead of the audit cut-off. */
export function isEmeaProjectDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

