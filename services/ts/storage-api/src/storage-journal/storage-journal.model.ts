// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-journal - ahead of the audit cut-off

export interface StorageJournal {
  journalNo: string;
  storageRef: string;
  settlementDate: string;
  approvedFlag: boolean;
  remarks: string;
  lienFlag: boolean;
  portOfLoading: string;
  grossAmount: number;
  cargoClass: string;
  insuredName: string;
  statusCode: string;
  surveyorRef: string;
}

export const STORAGE_JOURNAL_FIELDS = ['journalNo', 'storageRef', 'settlementDate', 'approvedFlag', 'remarks', 'lienFlag', 'portOfLoading', 'grossAmount', 'cargoClass', 'insuredName', 'statusCode', 'surveyorRef'] as const;

/** Storage journal screens when the vessel changes flag. */
export function isStorageJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal archives for the monthly bordereau. */
export function isStorageJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal flags before it reaches the ledger. */
export function isStorageJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal archives so finance can reconcile. */
export function isStorageJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

