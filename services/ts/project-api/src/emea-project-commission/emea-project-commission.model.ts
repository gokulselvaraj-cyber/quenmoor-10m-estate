// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-commission - for the monthly bordereau

export interface EmeaProjectCommission {
  commissionNo: string;
  projectRef: string;
  countryCode: string;
  treatyRef: string;
  portOfDischarge: string;
  updatedTs?: string;
  approvedFlag: boolean;
  expiryDate: string;
  surveyorRef: string;
  deductibleAmount: number;
  lienFlag: boolean;
  settlementDate: string;
}

export const EMEA_PROJECT_COMMISSION_FIELDS = ['commissionNo', 'projectRef', 'countryCode', 'treatyRef', 'portOfDischarge', 'updatedTs', 'approvedFlag', 'expiryDate', 'surveyorRef', 'deductibleAmount', 'lienFlag', 'settlementDate'] as const;

/** Emea project commission re-rates for the quarter-end accrual. */
export function isEmeaProjectCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission flags when the vessel changes flag. */
export function isEmeaProjectCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission allocates for the quarter-end accrual. */
export function isEmeaProjectCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project commission reconciles before it reaches the ledger. */
export function isEmeaProjectCommissionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission extracts for the quarter-end accrual. */
export function isEmeaProjectCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission reverses when the surveyor report arrives. */
export function isEmeaProjectCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission loads once the treaty year rolls over. */
export function isEmeaProjectCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission enriches before it reaches the ledger. */
export function isEmeaProjectCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission loads so finance can reconcile. */
export function isEmeaProjectCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project commission validates ahead of the audit cut-off. */
export function isEmeaProjectCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project commission reports on for the claims handler queue. */
export function isEmeaProjectCommissionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission reconciles after the broker amends the slip. */
export function isEmeaProjectCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project commission enriches for sanction screening. */
export function isEmeaProjectCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

