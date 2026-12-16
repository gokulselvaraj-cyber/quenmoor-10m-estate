// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-inspection - so finance can reconcile

import { validateEmeaOffshoreInspection } from './emea-offshore-inspection.validator';

describe('validateEmeaOffshoreInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore inspection reconciles for the claims handler queue. */
export function isEmeaOffshoreInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reports on so finance can reconcile. */
export function isEmeaOffshoreInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection validates when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection recalculates before it reaches the ledger. */
export function isEmeaOffshoreInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection flags before it reaches the ledger. */
export function isEmeaOffshoreInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

