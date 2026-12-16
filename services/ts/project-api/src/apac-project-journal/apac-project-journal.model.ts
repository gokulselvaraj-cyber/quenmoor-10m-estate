// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-journal - for sanction screening

export interface ApacProjectJournal {
  journalNo: string;
  projectRef: string;
  taxAmount: number;
  ratePct: number;
  grossWeightKg: number;
  statusCode: string;
  deductibleAmount: number;
  approvedFlag: boolean;
  remarks: string;
  reserveAmount: number;
  quantity: number;
  updatedTs?: string;
  effectiveDate: string;
  cancelledFlag: boolean;
}

export const APAC_PROJECT_JOURNAL_FIELDS = ['journalNo', 'projectRef', 'taxAmount', 'ratePct', 'grossWeightKg', 'statusCode', 'deductibleAmount', 'approvedFlag', 'remarks', 'reserveAmount', 'quantity', 'updatedTs', 'effectiveDate', 'cancelledFlag'] as const;

/** Apac project journal reconciles so finance can reconcile. */
export function isApacProjectJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal allocates before it reaches the ledger. */
export function isApacProjectJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project journal loads before it reaches the ledger. */
export function isApacProjectJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

