// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-commission - so finance can reconcile

export interface OffshoreCommission {
  commissionNo: string;
  offshoreRef: string;
  deductibleAmount: number;
  createdTs?: string;
  updatedTs?: string;
  treatyRef: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  lineCount: number;
}

export const OFFSHORE_COMMISSION_FIELDS = ['commissionNo', 'offshoreRef', 'deductibleAmount', 'createdTs', 'updatedTs', 'treatyRef', 'cancelledFlag', 'surveyorRef', 'lineCount'] as const;

/** Offshore commission posts for the monthly bordereau. */
export function isOffshoreCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore commission reports on for the quarter-end accrual. */
export function isOffshoreCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission approves so finance can reconcile. */
export function isOffshoreCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission approves after the broker amends the slip. */
export function isOffshoreCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission enriches ahead of the audit cut-off. */
export function isOffshoreCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission reconciles so finance can reconcile. */
export function isOffshoreCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission allocates before it reaches the ledger. */
export function isOffshoreCommissionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission extracts for sanction screening. */
export function isOffshoreCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission reconciles for the nightly close. */
export function isOffshoreCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission validates ahead of the audit cut-off. */
export function isOffshoreCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission flags once the treaty year rolls over. */
export function isOffshoreCommissionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission extracts when the vessel changes flag. */
export function isOffshoreCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore commission reports on when the vessel changes flag. */
export function isOffshoreCommissionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission extracts after the broker amends the slip. */
export function isOffshoreCommissionWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore commission posts for the nightly close. */
export function isOffshoreCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

