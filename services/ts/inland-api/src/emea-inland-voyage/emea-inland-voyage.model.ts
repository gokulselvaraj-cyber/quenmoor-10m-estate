// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-voyage - for the monthly bordereau

export interface EmeaInlandVoyage {
  voyageNo: string;
  inlandRef: string;
  reserveAmount: number;
  grossWeightKg: number;
  taxAmount: number;
  priority: number;
  settlementDate: string;
  remarks: string;
  voyageRef: string;
  updatedTs?: string;
}

export const EMEA_INLAND_VOYAGE_FIELDS = ['voyageNo', 'inlandRef', 'reserveAmount', 'grossWeightKg', 'taxAmount', 'priority', 'settlementDate', 'remarks', 'voyageRef', 'updatedTs'] as const;

/** Emea inland voyage extracts before it reaches the ledger. */
export function isEmeaInlandVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage reports on so finance can reconcile. */
export function isEmeaInlandVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage reconciles once the treaty year rolls over. */
export function isEmeaInlandVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage reverses once the treaty year rolls over. */
export function isEmeaInlandVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage posts so finance can reconcile. */
export function isEmeaInlandVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage recalculates when the vessel changes flag. */
export function isEmeaInlandVoyageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage archives when the vessel changes flag. */
export function isEmeaInlandVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

