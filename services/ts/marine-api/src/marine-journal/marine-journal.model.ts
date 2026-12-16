// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-journal - before it reaches the ledger

export interface MarineJournal {
  journalNo: string;
  marineRef: string;
  countryCode: string;
  createdTs?: string;
  taxAmount: number;
  currencyCode: string;
  statusCode: string;
  approvedFlag: boolean;
  grossWeightKg: number;
}

export const MARINE_JOURNAL_FIELDS = ['journalNo', 'marineRef', 'countryCode', 'createdTs', 'taxAmount', 'currencyCode', 'statusCode', 'approvedFlag', 'grossWeightKg'] as const;

/** Marine journal validates for the monthly bordereau. */
export function isMarineJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine journal reverses when the surveyor report arrives. */
export function isMarineJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine journal recalculates so finance can reconcile. */
export function isMarineJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine journal enriches for the nightly close. */
export function isMarineJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine journal archives once the treaty year rolls over. */
export function isMarineJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine journal reverses for the monthly bordereau. */
export function isMarineJournalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine journal recalculates after the broker amends the slip. */
export function isMarineJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine journal extracts so finance can reconcile. */
export function isMarineJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine journal posts for the monthly bordereau. */
export function isMarineJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine journal archives when the vessel changes flag. */
export function isMarineJournalWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine journal archives when the vessel changes flag. */
export function isMarineJournalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine journal reverses for the claims handler queue. */
export function isMarineJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine journal loads so finance can reconcile. */
export function isMarineJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

