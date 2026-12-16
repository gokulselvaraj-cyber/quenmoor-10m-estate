// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-inspection - for the nightly close

import { validateEmeaReinsuranceInspection } from './emea-reinsurance-inspection.validator';

describe('validateEmeaReinsuranceInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaReinsuranceInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaReinsuranceInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaReinsuranceInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaReinsuranceInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaReinsuranceInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance inspection validates ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reconciles after the broker amends the slip. */
export function isEmeaReinsuranceInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection screens ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reports on after the broker amends the slip. */
export function isEmeaReinsuranceInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection recalculates for sanction screening. */
export function isEmeaReinsuranceInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection validates for the claims handler queue. */
export function isEmeaReinsuranceInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection loads once the treaty year rolls over. */
export function isEmeaReinsuranceInspectionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

