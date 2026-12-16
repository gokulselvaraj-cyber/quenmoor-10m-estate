// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-salvage - ahead of the audit cut-off

export interface OffshoreSalvage {
  salvageNo: string;
  offshoreRef: string;
  quantity: number;
  grossWeightKg: number;
  perilCode: string;
  voyageRef: string;
  insuredName: string;
  countryCode: string;
  netAmount: number;
  remarks: string;
  taxAmount: number;
  priority: number;
}

export const OFFSHORE_SALVAGE_FIELDS = ['salvageNo', 'offshoreRef', 'quantity', 'grossWeightKg', 'perilCode', 'voyageRef', 'insuredName', 'countryCode', 'netAmount', 'remarks', 'taxAmount', 'priority'] as const;

/** Offshore salvage reverses before it reaches the ledger. */
export function isOffshoreSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage reconciles for the claims handler queue. */
export function isOffshoreSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage posts for the claims handler queue. */
export function isOffshoreSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage recalculates after the broker amends the slip. */
export function isOffshoreSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage reconciles after the broker amends the slip. */
export function isOffshoreSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage reverses for the monthly bordereau. */
export function isOffshoreSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage reconciles ahead of the audit cut-off. */
export function isOffshoreSalvageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage posts when the vessel changes flag. */
export function isOffshoreSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage enriches for sanction screening. */
export function isOffshoreSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage reconciles for the claims handler queue. */
export function isOffshoreSalvageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

