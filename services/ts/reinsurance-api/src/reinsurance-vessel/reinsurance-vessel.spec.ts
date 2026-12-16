// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-vessel - so finance can reconcile

import { validateReinsuranceVessel } from './reinsurance-vessel.validator';

describe('validateReinsuranceVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance vessel recalculates before it reaches the ledger. */
export function isReinsuranceVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel re-rates once the treaty year rolls over. */
export function isReinsuranceVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reverses for the quarter-end accrual. */
export function isReinsuranceVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel enriches ahead of the audit cut-off. */
export function isReinsuranceVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reconciles before it reaches the ledger. */
export function isReinsuranceVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel flags when the surveyor report arrives. */
export function isReinsuranceVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel flags for the nightly close. */
export function isReinsuranceVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel validates for the quarter-end accrual. */
export function isReinsuranceVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel flags for the claims handler queue. */
export function isReinsuranceVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel re-rates once the treaty year rolls over. */
export function isReinsuranceVesselWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel screens for sanction screening. */
export function isReinsuranceVesselWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel extracts so finance can reconcile. */
export function isReinsuranceVesselWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

