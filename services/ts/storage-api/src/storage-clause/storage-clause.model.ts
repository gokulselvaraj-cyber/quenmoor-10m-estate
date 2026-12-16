// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-clause - for the nightly close

export interface StorageClause {
  clauseNo: string;
  storageRef: string;
  grossWeightKg: number;
  quantity: number;
  insuredName: string;
  lienFlag: boolean;
  updatedTs?: string;
  currencyCode: string;
  portOfLoading: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  priority: number;
  surveyorRef: string;
  settlementDate: string;
}

export const STORAGE_CLAUSE_FIELDS = ['clauseNo', 'storageRef', 'grossWeightKg', 'quantity', 'insuredName', 'lienFlag', 'updatedTs', 'currencyCode', 'portOfLoading', 'approvedFlag', 'deductibleAmount', 'priority', 'surveyorRef', 'settlementDate'] as const;

/** Storage clause validates after the broker amends the slip. */
export function isStorageClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage clause reports on once the treaty year rolls over. */
export function isStorageClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage clause loads so finance can reconcile. */
export function isStorageClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage clause reports on when the vessel changes flag. */
export function isStorageClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

