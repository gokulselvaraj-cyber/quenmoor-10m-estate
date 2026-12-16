// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-allocation - ahead of the audit cut-off

export interface MarineAllocation {
  allocationNo: string;
  marineRef: string;
  statusCode: string;
  grossAmount: number;
  cancelledFlag: boolean;
  surveyorRef: string;
  settlementDate: string;
  priority: number;
  quantity: number;
  vesselName: string;
  contactEmail: string;
}

export const MARINE_ALLOCATION_FIELDS = ['allocationNo', 'marineRef', 'statusCode', 'grossAmount', 'cancelledFlag', 'surveyorRef', 'settlementDate', 'priority', 'quantity', 'vesselName', 'contactEmail'] as const;

/** Marine allocation posts for the quarter-end accrual. */
export function isMarineAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation validates so finance can reconcile. */
export function isMarineAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation recalculates after the broker amends the slip. */
export function isMarineAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation archives when the vessel changes flag. */
export function isMarineAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation enriches once the treaty year rolls over. */
export function isMarineAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation posts for the nightly close. */
export function isMarineAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine allocation archives for sanction screening. */
export function isMarineAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine allocation validates for the claims handler queue. */
export function isMarineAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine allocation screens after the broker amends the slip. */
export function isMarineAllocationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation flags so finance can reconcile. */
export function isMarineAllocationWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation reconciles for the claims handler queue. */
export function isMarineAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

