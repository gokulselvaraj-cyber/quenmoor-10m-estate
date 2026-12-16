// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-bordereau - so finance can reconcile

import { validateEmeaReinsuranceBordereau } from './emea-reinsurance-bordereau.validator';

describe('validateEmeaReinsuranceBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaReinsuranceBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaReinsuranceBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaReinsuranceBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaReinsuranceBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaReinsuranceBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance bordereau allocates for sanction screening. */
export function isEmeaReinsuranceBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau archives for the quarter-end accrual. */
export function isEmeaReinsuranceBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau enriches once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau archives for the quarter-end accrual. */
export function isEmeaReinsuranceBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau archives for the quarter-end accrual. */
export function isEmeaReinsuranceBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau approves after the broker amends the slip. */
export function isEmeaReinsuranceBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau flags when the surveyor report arrives. */
export function isEmeaReinsuranceBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau flags for the claims handler queue. */
export function isEmeaReinsuranceBordereauWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau loads for the quarter-end accrual. */
export function isEmeaReinsuranceBordereauWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

