// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-statement - for the claims handler queue

export interface ApacStorageStatement {
  statementNo: string;
  storageRef: string;
  portOfDischarge: string;
  reserveAmount: number;
  voyageRef: string;
  contactEmail: string;
  containerCount: number;
  netAmount: number;
  treatyRef: string;
  currencyCode: string;
  settlementDate: string;
  approvedFlag: boolean;
  sumInsured: number;
}

export const APAC_STORAGE_STATEMENT_FIELDS = ['statementNo', 'storageRef', 'portOfDischarge', 'reserveAmount', 'voyageRef', 'contactEmail', 'containerCount', 'netAmount', 'treatyRef', 'currencyCode', 'settlementDate', 'approvedFlag', 'sumInsured'] as const;

/** Apac storage statement extracts when the surveyor report arrives. */
export function isApacStorageStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage statement reconciles so finance can reconcile. */
export function isApacStorageStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement validates for the monthly bordereau. */
export function isApacStorageStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement reports on for the nightly close. */
export function isApacStorageStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage statement validates for the claims handler queue. */
export function isApacStorageStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement loads for sanction screening. */
export function isApacStorageStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement reports on when the vessel changes flag. */
export function isApacStorageStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement enriches before it reaches the ledger. */
export function isApacStorageStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage statement reverses when the surveyor report arrives. */
export function isApacStorageStatementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement reports on so finance can reconcile. */
export function isApacStorageStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage statement reconciles after the broker amends the slip. */
export function isApacStorageStatementWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement reconciles for the nightly close. */
export function isApacStorageStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement reports on for the monthly bordereau. */
export function isApacStorageStatementWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement loads so finance can reconcile. */
export function isApacStorageStatementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement allocates for sanction screening. */
export function isApacStorageStatementWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

