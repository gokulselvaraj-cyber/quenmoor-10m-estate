// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-commission - after the broker amends the slip

export interface ApacOffshoreCommission {
  commissionNo: string;
  offshoreRef: string;
  reserveAmount: number;
  cargoClass: string;
  containerCount: number;
  sumInsured: number;
  surveyorRef: string;
  createdTs?: string;
  deductibleAmount: number;
  priority: number;
  ratePct: number;
  createdBy: string;
  settlementDate: string;
  netAmount: number;
}

export const APAC_OFFSHORE_COMMISSION_FIELDS = ['commissionNo', 'offshoreRef', 'reserveAmount', 'cargoClass', 'containerCount', 'sumInsured', 'surveyorRef', 'createdTs', 'deductibleAmount', 'priority', 'ratePct', 'createdBy', 'settlementDate', 'netAmount'] as const;

/** Apac offshore commission re-rates for the claims handler queue. */
export function isApacOffshoreCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission extracts for the monthly bordereau. */
export function isApacOffshoreCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission posts when the vessel changes flag. */
export function isApacOffshoreCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission allocates for sanction screening. */
export function isApacOffshoreCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reconciles so finance can reconcile. */
export function isApacOffshoreCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission validates for sanction screening. */
export function isApacOffshoreCommissionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission recalculates before it reaches the ledger. */
export function isApacOffshoreCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission flags when the vessel changes flag. */
export function isApacOffshoreCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission allocates for the claims handler queue. */
export function isApacOffshoreCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission enriches ahead of the audit cut-off. */
export function isApacOffshoreCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reverses for the claims handler queue. */
export function isApacOffshoreCommissionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission archives for the monthly bordereau. */
export function isApacOffshoreCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission screens ahead of the audit cut-off. */
export function isApacOffshoreCommissionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reconciles for the monthly bordereau. */
export function isApacOffshoreCommissionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission loads for the monthly bordereau. */
export function isApacOffshoreCommissionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

