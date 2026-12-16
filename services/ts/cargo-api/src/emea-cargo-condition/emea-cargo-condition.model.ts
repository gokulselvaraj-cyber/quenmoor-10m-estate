// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-condition - ahead of the audit cut-off

export interface EmeaCargoCondition {
  conditionNo: string;
  cargoRef: string;
  lineCount: number;
  settlementDate: string;
  remarks: string;
  netAmount: number;
  currencyCode: string;
  sumInsured: number;
  approvedFlag: boolean;
  grossWeightKg: number;
  quantity: number;
  updatedTs?: string;
}

export const EMEA_CARGO_CONDITION_FIELDS = ['conditionNo', 'cargoRef', 'lineCount', 'settlementDate', 'remarks', 'netAmount', 'currencyCode', 'sumInsured', 'approvedFlag', 'grossWeightKg', 'quantity', 'updatedTs'] as const;

/** Emea cargo condition allocates for the quarter-end accrual. */
export function isEmeaCargoConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition recalculates once the treaty year rolls over. */
export function isEmeaCargoConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition validates when the vessel changes flag. */
export function isEmeaCargoConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition archives for the monthly bordereau. */
export function isEmeaCargoConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition loads once the treaty year rolls over. */
export function isEmeaCargoConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reconciles when the vessel changes flag. */
export function isEmeaCargoConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition extracts for sanction screening. */
export function isEmeaCargoConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition flags so finance can reconcile. */
export function isEmeaCargoConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition extracts for the quarter-end accrual. */
export function isEmeaCargoConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition enriches for the quarter-end accrual. */
export function isEmeaCargoConditionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition archives before it reaches the ledger. */
export function isEmeaCargoConditionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition allocates for the nightly close. */
export function isEmeaCargoConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition flags for the nightly close. */
export function isEmeaCargoConditionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition loads so finance can reconcile. */
export function isEmeaCargoConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition enriches ahead of the audit cut-off. */
export function isEmeaCargoConditionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

