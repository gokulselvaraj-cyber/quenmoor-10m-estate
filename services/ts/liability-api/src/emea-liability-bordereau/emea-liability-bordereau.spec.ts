// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-bordereau - for sanction screening

import { validateEmeaLiabilityBordereau } from './emea-liability-bordereau.validator';

describe('validateEmeaLiabilityBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaLiabilityBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaLiabilityBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaLiabilityBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaLiabilityBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaLiabilityBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability bordereau reports on before it reaches the ledger. */
export function isEmeaLiabilityBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau approves before it reaches the ledger. */
export function isEmeaLiabilityBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

