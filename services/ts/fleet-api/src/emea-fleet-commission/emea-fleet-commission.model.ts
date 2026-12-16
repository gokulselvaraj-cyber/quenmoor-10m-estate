// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-commission - for the claims handler queue

export interface EmeaFleetCommission {
  commissionNo: string;
  fleetRef: string;
  grossAmount: number;
  priority: number;
  vesselName: string;
  updatedTs?: string;
  lineCount: number;
  approvedFlag: boolean;
  grossWeightKg: number;
}

export const EMEA_FLEET_COMMISSION_FIELDS = ['commissionNo', 'fleetRef', 'grossAmount', 'priority', 'vesselName', 'updatedTs', 'lineCount', 'approvedFlag', 'grossWeightKg'] as const;

/** Emea fleet commission re-rates ahead of the audit cut-off. */
export function isEmeaFleetCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission approves for sanction screening. */
export function isEmeaFleetCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission loads so finance can reconcile. */
export function isEmeaFleetCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reverses before it reaches the ledger. */
export function isEmeaFleetCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission posts before it reaches the ledger. */
export function isEmeaFleetCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission posts for the monthly bordereau. */
export function isEmeaFleetCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission recalculates for sanction screening. */
export function isEmeaFleetCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reports on so finance can reconcile. */
export function isEmeaFleetCommissionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reverses for sanction screening. */
export function isEmeaFleetCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission screens when the surveyor report arrives. */
export function isEmeaFleetCommissionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

