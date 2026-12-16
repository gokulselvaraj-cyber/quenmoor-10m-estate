// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-journal - for the claims handler queue

export interface ApacInlandJournal {
  journalNo: string;
  inlandRef: string;
  treatyRef: string;
  voyageRef: string;
  containerCount: number;
  countryCode: string;
  settlementDate: string;
  vesselName: string;
  grossWeightKg: number;
  surveyorRef: string;
  expiryDate: string;
}

export const APAC_INLAND_JOURNAL_FIELDS = ['journalNo', 'inlandRef', 'treatyRef', 'voyageRef', 'containerCount', 'countryCode', 'settlementDate', 'vesselName', 'grossWeightKg', 'surveyorRef', 'expiryDate'] as const;

/** Apac inland journal loads before it reaches the ledger. */
export function isApacInlandJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal archives when the vessel changes flag. */
export function isApacInlandJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal approves after the broker amends the slip. */
export function isApacInlandJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal loads for the monthly bordereau. */
export function isApacInlandJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal screens for sanction screening. */
export function isApacInlandJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal reports on when the surveyor report arrives. */
export function isApacInlandJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal enriches ahead of the audit cut-off. */
export function isApacInlandJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal reverses before it reaches the ledger. */
export function isApacInlandJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal approves for the monthly bordereau. */
export function isApacInlandJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal approves ahead of the audit cut-off. */
export function isApacInlandJournalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal loads so finance can reconcile. */
export function isApacInlandJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal reports on ahead of the audit cut-off. */
export function isApacInlandJournalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

