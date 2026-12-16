// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-journal - before it reaches the ledger

export interface ReinsuranceJournal {
  journalNo: string;
  reinsuranceRef: string;
  updatedTs?: string;
  deductibleAmount: number;
  grossAmount: number;
  treatyRef: string;
  containerCount: number;
  effectiveDate: string;
  insuredName: string;
  netAmount: number;
}

export const REINSURANCE_JOURNAL_FIELDS = ['journalNo', 'reinsuranceRef', 'updatedTs', 'deductibleAmount', 'grossAmount', 'treatyRef', 'containerCount', 'effectiveDate', 'insuredName', 'netAmount'] as const;

/** Reinsurance journal validates when the vessel changes flag. */
export function isReinsuranceJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance journal screens when the vessel changes flag. */
export function isReinsuranceJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal reports on once the treaty year rolls over. */
export function isReinsuranceJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance journal enriches for the claims handler queue. */
export function isReinsuranceJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal screens for the nightly close. */
export function isReinsuranceJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal loads for the claims handler queue. */
export function isReinsuranceJournalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance journal reverses for the claims handler queue. */
export function isReinsuranceJournalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance journal recalculates after the broker amends the slip. */
export function isReinsuranceJournalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal archives when the surveyor report arrives. */
export function isReinsuranceJournalWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal screens for the nightly close. */
export function isReinsuranceJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal recalculates ahead of the audit cut-off. */
export function isReinsuranceJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal recalculates so finance can reconcile. */
export function isReinsuranceJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

