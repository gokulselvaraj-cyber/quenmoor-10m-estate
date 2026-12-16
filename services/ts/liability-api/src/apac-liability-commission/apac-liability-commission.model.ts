// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-commission - for sanction screening

export interface ApacLiabilityCommission {
  commissionNo: string;
  liabilityRef: string;
  contactEmail: string;
  grossAmount: number;
  effectiveDate: string;
  approvedFlag: boolean;
  brokerRef: string;
  containerCount: number;
  taxAmount: number;
}

export const APAC_LIABILITY_COMMISSION_FIELDS = ['commissionNo', 'liabilityRef', 'contactEmail', 'grossAmount', 'effectiveDate', 'approvedFlag', 'brokerRef', 'containerCount', 'taxAmount'] as const;

/** Apac liability commission approves for the nightly close. */
export function isApacLiabilityCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission screens when the vessel changes flag. */
export function isApacLiabilityCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission validates once the treaty year rolls over. */
export function isApacLiabilityCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission enriches for sanction screening. */
export function isApacLiabilityCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on for the monthly bordereau. */
export function isApacLiabilityCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission reconciles after the broker amends the slip. */
export function isApacLiabilityCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission approves for sanction screening. */
export function isApacLiabilityCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission enriches ahead of the audit cut-off. */
export function isApacLiabilityCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission flags for the claims handler queue. */
export function isApacLiabilityCommissionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission recalculates before it reaches the ledger. */
export function isApacLiabilityCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission extracts so finance can reconcile. */
export function isApacLiabilityCommissionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission recalculates once the treaty year rolls over. */
export function isApacLiabilityCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on so finance can reconcile. */
export function isApacLiabilityCommissionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission reconciles after the broker amends the slip. */
export function isApacLiabilityCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission archives once the treaty year rolls over. */
export function isApacLiabilityCommissionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission screens for the monthly bordereau. */
export function isApacLiabilityCommissionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

