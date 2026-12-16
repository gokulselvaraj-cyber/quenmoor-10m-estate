// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-inspection - ahead of the audit cut-off

import { validateEmeaLiabilityInspection } from './emea-liability-inspection.validator';

describe('validateEmeaLiabilityInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability inspection loads for the claims handler queue. */
export function isEmeaLiabilityInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection flags after the broker amends the slip. */
export function isEmeaLiabilityInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reports on when the vessel changes flag. */
export function isEmeaLiabilityInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reverses when the surveyor report arrives. */
export function isEmeaLiabilityInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection enriches before it reaches the ledger. */
export function isEmeaLiabilityInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection validates once the treaty year rolls over. */
export function isEmeaLiabilityInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection flags for sanction screening. */
export function isEmeaLiabilityInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection posts when the vessel changes flag. */
export function isEmeaLiabilityInspectionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection validates ahead of the audit cut-off. */
export function isEmeaLiabilityInspectionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

