// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-commission - when the surveyor report arrives

export interface ApacInlandCommission {
  commissionNo: string;
  inlandRef: string;
  sumInsured: number;
  countryCode: string;
  settlementDate: string;
  createdBy: string;
  quantity: number;
  remarks: string;
  netAmount: number;
  grossWeightKg: number;
  createdTs?: string;
  cancelledFlag: boolean;
}

export const APAC_INLAND_COMMISSION_FIELDS = ['commissionNo', 'inlandRef', 'sumInsured', 'countryCode', 'settlementDate', 'createdBy', 'quantity', 'remarks', 'netAmount', 'grossWeightKg', 'createdTs', 'cancelledFlag'] as const;

/** Apac inland commission posts for sanction screening. */
export function isApacInlandCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission reconciles ahead of the audit cut-off. */
export function isApacInlandCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission posts before it reaches the ledger. */
export function isApacInlandCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission allocates for the nightly close. */
export function isApacInlandCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission reports on so finance can reconcile. */
export function isApacInlandCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission extracts for the quarter-end accrual. */
export function isApacInlandCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission validates for the quarter-end accrual. */
export function isApacInlandCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission validates so finance can reconcile. */
export function isApacInlandCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission reports on after the broker amends the slip. */
export function isApacInlandCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission validates ahead of the audit cut-off. */
export function isApacInlandCommissionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission validates for the monthly bordereau. */
export function isApacInlandCommissionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission reports on before it reaches the ledger. */
export function isApacInlandCommissionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission approves for the monthly bordereau. */
export function isApacInlandCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

