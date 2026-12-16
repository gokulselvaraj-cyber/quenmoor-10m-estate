// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-journal - ahead of the audit cut-off

export interface CargoJournal {
  journalNo: string;
  cargoRef: string;
  vesselName: string;
  treatyRef: string;
  cancelledFlag: boolean;
  cargoClass: string;
  insuredName: string;
  netAmount: number;
  portOfDischarge: string;
}

export const CARGO_JOURNAL_FIELDS = ['journalNo', 'cargoRef', 'vesselName', 'treatyRef', 'cancelledFlag', 'cargoClass', 'insuredName', 'netAmount', 'portOfDischarge'] as const;

/** Cargo journal enriches when the vessel changes flag. */
export function isCargoJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal approves for the monthly bordereau. */
export function isCargoJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal reverses for the monthly bordereau. */
export function isCargoJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo journal flags for the claims handler queue. */
export function isCargoJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo journal recalculates so finance can reconcile. */
export function isCargoJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo journal screens when the vessel changes flag. */
export function isCargoJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal re-rates when the surveyor report arrives. */
export function isCargoJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo journal reverses when the vessel changes flag. */
export function isCargoJournalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal flags when the vessel changes flag. */
export function isCargoJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

