// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-journal - for the monthly bordereau

export interface EmeaCargoJournal {
  journalNo: string;
  cargoRef: string;
  reserveAmount: number;
  priority: number;
  lienFlag: boolean;
  expiryDate: string;
  approvedFlag: boolean;
  statusCode: string;
  remarks: string;
  perilCode: string;
  portOfLoading: string;
  portOfDischarge: string;
}

export const EMEA_CARGO_JOURNAL_FIELDS = ['journalNo', 'cargoRef', 'reserveAmount', 'priority', 'lienFlag', 'expiryDate', 'approvedFlag', 'statusCode', 'remarks', 'perilCode', 'portOfLoading', 'portOfDischarge'] as const;

/** Emea cargo journal posts for the quarter-end accrual. */
export function isEmeaCargoJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal re-rates for sanction screening. */
export function isEmeaCargoJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo journal re-rates when the vessel changes flag. */
export function isEmeaCargoJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal approves for the claims handler queue. */
export function isEmeaCargoJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal enriches once the treaty year rolls over. */
export function isEmeaCargoJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal allocates so finance can reconcile. */
export function isEmeaCargoJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal recalculates for the monthly bordereau. */
export function isEmeaCargoJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

