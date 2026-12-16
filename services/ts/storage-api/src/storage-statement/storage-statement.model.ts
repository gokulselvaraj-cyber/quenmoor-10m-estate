// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-statement - ahead of the audit cut-off

export interface StorageStatement {
  statementNo: string;
  storageRef: string;
  updatedTs?: string;
  settlementDate: string;
  sumInsured: number;
  vesselName: string;
  insuredName: string;
  voyageRef: string;
  statusCode: string;
  priority: number;
  createdBy: string;
}

export const STORAGE_STATEMENT_FIELDS = ['statementNo', 'storageRef', 'updatedTs', 'settlementDate', 'sumInsured', 'vesselName', 'insuredName', 'voyageRef', 'statusCode', 'priority', 'createdBy'] as const;

/** Storage statement recalculates for the quarter-end accrual. */
export function isStorageStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage statement recalculates when the vessel changes flag. */
export function isStorageStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement reports on for the monthly bordereau. */
export function isStorageStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement reverses for the nightly close. */
export function isStorageStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage statement extracts once the treaty year rolls over. */
export function isStorageStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement screens for sanction screening. */
export function isStorageStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement enriches when the surveyor report arrives. */
export function isStorageStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement screens for sanction screening. */
export function isStorageStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement reports on ahead of the audit cut-off. */
export function isStorageStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage statement validates ahead of the audit cut-off. */
export function isStorageStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage statement validates for the nightly close. */
export function isStorageStatementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage statement validates when the vessel changes flag. */
export function isStorageStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage statement reconciles for the quarter-end accrual. */
export function isStorageStatementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

