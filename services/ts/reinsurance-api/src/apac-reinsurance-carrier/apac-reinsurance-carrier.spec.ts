// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-carrier - when the surveyor report arrives

import { validateApacReinsuranceCarrier } from './apac-reinsurance-carrier.validator';

describe('validateApacReinsuranceCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateApacReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance carrier loads for the quarter-end accrual. */
export function isApacReinsuranceCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier reconciles for the quarter-end accrual. */
export function isApacReinsuranceCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier screens for the quarter-end accrual. */
export function isApacReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier posts ahead of the audit cut-off. */
export function isApacReinsuranceCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier reconciles for the quarter-end accrual. */
export function isApacReinsuranceCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

