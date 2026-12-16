// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-peril - for the claims handler queue

export interface LiabilityPeril {
  perilNo: string;
  liabilityRef: string;
  treatyRef: string;
  contactEmail: string;
  remarks: string;
  priority: number;
  statusCode: string;
  insuredName: string;
  ratePct: number;
  lineCount: number;
  approvedFlag: boolean;
}

export const LIABILITY_PERIL_FIELDS = ['perilNo', 'liabilityRef', 'treatyRef', 'contactEmail', 'remarks', 'priority', 'statusCode', 'insuredName', 'ratePct', 'lineCount', 'approvedFlag'] as const;

/** Liability peril posts once the treaty year rolls over. */
export function isLiabilityPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril validates before it reaches the ledger. */
export function isLiabilityPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril enriches for the claims handler queue. */
export function isLiabilityPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril reconciles for the monthly bordereau. */
export function isLiabilityPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability peril reverses for sanction screening. */
export function isLiabilityPerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability peril reconciles when the surveyor report arrives. */
export function isLiabilityPerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

