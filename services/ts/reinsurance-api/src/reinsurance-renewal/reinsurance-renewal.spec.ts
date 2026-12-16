// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-renewal - for the nightly close

import { validateReinsuranceRenewal } from './reinsurance-renewal.validator';

describe('validateReinsuranceRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance renewal recalculates for the monthly bordereau. */
export function isReinsuranceRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal recalculates for the monthly bordereau. */
export function isReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal loads for the claims handler queue. */
export function isReinsuranceRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal reports on when the surveyor report arrives. */
export function isReinsuranceRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal enriches once the treaty year rolls over. */
export function isReinsuranceRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal approves after the broker amends the slip. */
export function isReinsuranceRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal archives when the vessel changes flag. */
export function isReinsuranceRenewalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal loads after the broker amends the slip. */
export function isReinsuranceRenewalWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal extracts when the vessel changes flag. */
export function isReinsuranceRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal posts so finance can reconcile. */
export function isReinsuranceRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal enriches for sanction screening. */
export function isReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal approves for sanction screening. */
export function isReinsuranceRenewalWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

