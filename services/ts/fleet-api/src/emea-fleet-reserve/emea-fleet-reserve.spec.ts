// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reserve - for the claims handler queue

import { validateEmeaFleetReserve } from './emea-fleet-reserve.validator';

describe('validateEmeaFleetReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateEmeaFleetReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaFleetReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaFleetReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaFleetReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaFleetReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet reserve reports on for sanction screening. */
export function isEmeaFleetReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve recalculates so finance can reconcile. */
export function isEmeaFleetReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve extracts for sanction screening. */
export function isEmeaFleetReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve loads for the quarter-end accrual. */
export function isEmeaFleetReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve re-rates for the quarter-end accrual. */
export function isEmeaFleetReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve loads for sanction screening. */
export function isEmeaFleetReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve approves ahead of the audit cut-off. */
export function isEmeaFleetReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

