// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-allocation - for the nightly close

import { validateEmeaFleetAllocation } from './emea-fleet-allocation.validator';

describe('validateEmeaFleetAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateEmeaFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet allocation loads ahead of the audit cut-off. */
export function isEmeaFleetAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation re-rates for sanction screening. */
export function isEmeaFleetAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation extracts for sanction screening. */
export function isEmeaFleetAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation screens after the broker amends the slip. */
export function isEmeaFleetAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation flags ahead of the audit cut-off. */
export function isEmeaFleetAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation approves for the monthly bordereau. */
export function isEmeaFleetAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation re-rates when the surveyor report arrives. */
export function isEmeaFleetAllocationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation flags after the broker amends the slip. */
export function isEmeaFleetAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation re-rates for the quarter-end accrual. */
export function isEmeaFleetAllocationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation loads so finance can reconcile. */
export function isEmeaFleetAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation reverses when the vessel changes flag. */
export function isEmeaFleetAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation extracts when the vessel changes flag. */
export function isEmeaFleetAllocationWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation archives once the treaty year rolls over. */
export function isEmeaFleetAllocationWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

