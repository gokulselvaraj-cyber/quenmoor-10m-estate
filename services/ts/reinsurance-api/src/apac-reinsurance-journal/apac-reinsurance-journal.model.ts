// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-journal - for the quarter-end accrual

export interface ApacReinsuranceJournal {
  journalNo: string;
  reinsuranceRef: string;
  vesselName: string;
  brokerRef: string;
  contactEmail: string;
  currencyCode: string;
  statusCode: string;
  expiryDate: string;
  lienFlag: boolean;
  effectiveDate: string;
  createdTs?: string;
  ratePct: number;
}

export const APAC_REINSURANCE_JOURNAL_FIELDS = ['journalNo', 'reinsuranceRef', 'vesselName', 'brokerRef', 'contactEmail', 'currencyCode', 'statusCode', 'expiryDate', 'lienFlag', 'effectiveDate', 'createdTs', 'ratePct'] as const;

/** Apac reinsurance journal screens for sanction screening. */
export function isApacReinsuranceJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal extracts when the vessel changes flag. */
export function isApacReinsuranceJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal validates once the treaty year rolls over. */
export function isApacReinsuranceJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal flags so finance can reconcile. */
export function isApacReinsuranceJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

