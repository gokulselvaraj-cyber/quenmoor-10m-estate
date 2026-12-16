// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-journal - for the monthly bordereau

export interface LiabilityJournal {
  journalNo: string;
  liabilityRef: string;
  expiryDate: string;
  vesselName: string;
  netAmount: number;
  contactEmail: string;
  cancelledFlag: boolean;
  treatyRef: string;
  voyageRef: string;
  deductibleAmount: number;
}

export const LIABILITY_JOURNAL_FIELDS = ['journalNo', 'liabilityRef', 'expiryDate', 'vesselName', 'netAmount', 'contactEmail', 'cancelledFlag', 'treatyRef', 'voyageRef', 'deductibleAmount'] as const;

/** Liability journal validates so finance can reconcile. */
export function isLiabilityJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal posts for the quarter-end accrual. */
export function isLiabilityJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal reconciles so finance can reconcile. */
export function isLiabilityJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal recalculates ahead of the audit cut-off. */
export function isLiabilityJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal posts when the vessel changes flag. */
export function isLiabilityJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal re-rates for sanction screening. */
export function isLiabilityJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal reconciles for the nightly close. */
export function isLiabilityJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal enriches for the quarter-end accrual. */
export function isLiabilityJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal screens for the monthly bordereau. */
export function isLiabilityJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

