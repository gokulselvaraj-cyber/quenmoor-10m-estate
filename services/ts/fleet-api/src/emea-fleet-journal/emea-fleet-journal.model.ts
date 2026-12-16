// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-journal - before it reaches the ledger

export interface EmeaFleetJournal {
  journalNo: string;
  fleetRef: string;
  expiryDate: string;
  statusCode: string;
  cargoClass: string;
  sumInsured: number;
  voyageRef: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  countryCode: string;
}

export const EMEA_FLEET_JOURNAL_FIELDS = ['journalNo', 'fleetRef', 'expiryDate', 'statusCode', 'cargoClass', 'sumInsured', 'voyageRef', 'approvedFlag', 'grossWeightKg', 'countryCode'] as const;

/** Emea fleet journal reverses for sanction screening. */
export function isEmeaFleetJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reports on for the claims handler queue. */
export function isEmeaFleetJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reports on for sanction screening. */
export function isEmeaFleetJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal recalculates ahead of the audit cut-off. */
export function isEmeaFleetJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal posts for the claims handler queue. */
export function isEmeaFleetJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal allocates for the nightly close. */
export function isEmeaFleetJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal posts so finance can reconcile. */
export function isEmeaFleetJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal posts so finance can reconcile. */
export function isEmeaFleetJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal posts for the quarter-end accrual. */
export function isEmeaFleetJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal recalculates for sanction screening. */
export function isEmeaFleetJournalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal loads once the treaty year rolls over. */
export function isEmeaFleetJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal flags before it reaches the ledger. */
export function isEmeaFleetJournalWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

