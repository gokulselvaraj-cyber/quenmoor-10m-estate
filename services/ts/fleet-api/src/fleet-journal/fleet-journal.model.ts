// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-journal - ahead of the audit cut-off

export interface FleetJournal {
  journalNo: string;
  fleetRef: string;
  createdBy: string;
  approvedFlag: boolean;
  effectiveDate: string;
  vesselName: string;
  portOfDischarge: string;
  treatyRef: string;
  settlementDate: string;
  updatedTs?: string;
  insuredName: string;
}

export const FLEET_JOURNAL_FIELDS = ['journalNo', 'fleetRef', 'createdBy', 'approvedFlag', 'effectiveDate', 'vesselName', 'portOfDischarge', 'treatyRef', 'settlementDate', 'updatedTs', 'insuredName'] as const;

/** Fleet journal enriches when the vessel changes flag. */
export function isFleetJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal flags for the monthly bordereau. */
export function isFleetJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet journal flags so finance can reconcile. */
export function isFleetJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal loads when the vessel changes flag. */
export function isFleetJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal archives for sanction screening. */
export function isFleetJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet journal reports on after the broker amends the slip. */
export function isFleetJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

