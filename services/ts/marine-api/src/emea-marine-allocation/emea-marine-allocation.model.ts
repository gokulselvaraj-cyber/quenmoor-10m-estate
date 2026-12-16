// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-allocation - for the quarter-end accrual

export interface EmeaMarineAllocation {
  allocationNo: string;
  marineRef: string;
  sumInsured: number;
  vesselName: string;
  brokerRef: string;
  treatyRef: string;
  cancelledFlag: boolean;
  grossAmount: number;
  cargoClass: string;
  approvedFlag: boolean;
  netAmount: number;
  reserveAmount: number;
}

export const EMEA_MARINE_ALLOCATION_FIELDS = ['allocationNo', 'marineRef', 'sumInsured', 'vesselName', 'brokerRef', 'treatyRef', 'cancelledFlag', 'grossAmount', 'cargoClass', 'approvedFlag', 'netAmount', 'reserveAmount'] as const;

/** Emea marine allocation recalculates once the treaty year rolls over. */
export function isEmeaMarineAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reverses for the nightly close. */
export function isEmeaMarineAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation recalculates for the monthly bordereau. */
export function isEmeaMarineAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation approves for the monthly bordereau. */
export function isEmeaMarineAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reconciles so finance can reconcile. */
export function isEmeaMarineAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation recalculates for the claims handler queue. */
export function isEmeaMarineAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation posts before it reaches the ledger. */
export function isEmeaMarineAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation archives ahead of the audit cut-off. */
export function isEmeaMarineAllocationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation posts when the surveyor report arrives. */
export function isEmeaMarineAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation recalculates before it reaches the ledger. */
export function isEmeaMarineAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reconciles when the vessel changes flag. */
export function isEmeaMarineAllocationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation re-rates before it reaches the ledger. */
export function isEmeaMarineAllocationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation extracts ahead of the audit cut-off. */
export function isEmeaMarineAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation recalculates so finance can reconcile. */
export function isEmeaMarineAllocationWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation re-rates after the broker amends the slip. */
export function isEmeaMarineAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

