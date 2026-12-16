// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-inspection - before it reaches the ledger

import { validateEmeaProjectInspection } from './emea-project-inspection.validator';

describe('validateEmeaProjectInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaProjectInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaProjectInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaProjectInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaProjectInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaProjectInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project inspection posts once the treaty year rolls over. */
export function isEmeaProjectInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection allocates once the treaty year rolls over. */
export function isEmeaProjectInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection enriches when the surveyor report arrives. */
export function isEmeaProjectInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection archives before it reaches the ledger. */
export function isEmeaProjectInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection approves for the claims handler queue. */
export function isEmeaProjectInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection validates ahead of the audit cut-off. */
export function isEmeaProjectInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

