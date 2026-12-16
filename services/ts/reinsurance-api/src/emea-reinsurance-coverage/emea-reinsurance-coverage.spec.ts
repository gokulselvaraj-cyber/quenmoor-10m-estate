// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-coverage - when the vessel changes flag

import { validateEmeaReinsuranceCoverage } from './emea-reinsurance-coverage.validator';

describe('validateEmeaReinsuranceCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaReinsuranceCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaReinsuranceCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaReinsuranceCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaReinsuranceCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaReinsuranceCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance coverage extracts once the treaty year rolls over. */
export function isEmeaReinsuranceCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage flags before it reaches the ledger. */
export function isEmeaReinsuranceCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage approves for the quarter-end accrual. */
export function isEmeaReinsuranceCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reverses before it reaches the ledger. */
export function isEmeaReinsuranceCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage validates for the quarter-end accrual. */
export function isEmeaReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage extracts for sanction screening. */
export function isEmeaReinsuranceCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage screens for sanction screening. */
export function isEmeaReinsuranceCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage enriches for sanction screening. */
export function isEmeaReinsuranceCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage archives for the monthly bordereau. */
export function isEmeaReinsuranceCoverageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage flags for the claims handler queue. */
export function isEmeaReinsuranceCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage extracts when the vessel changes flag. */
export function isEmeaReinsuranceCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reports on for the quarter-end accrual. */
export function isEmeaReinsuranceCoverageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

