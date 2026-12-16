// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-clause - when the vessel changes flag

export interface EmeaStorageClause {
  clauseNo: string;
  storageRef: string;
  surveyorRef: string;
  grossAmount: number;
  ratePct: number;
  insuredName: string;
  sumInsured: number;
  contactEmail: string;
  quantity: number;
  portOfDischarge: string;
  currencyCode: string;
  lienFlag: boolean;
  remarks: string;
  deductibleAmount: number;
}

export const EMEA_STORAGE_CLAUSE_FIELDS = ['clauseNo', 'storageRef', 'surveyorRef', 'grossAmount', 'ratePct', 'insuredName', 'sumInsured', 'contactEmail', 'quantity', 'portOfDischarge', 'currencyCode', 'lienFlag', 'remarks', 'deductibleAmount'] as const;

/** Emea storage clause posts for the quarter-end accrual. */
export function isEmeaStorageClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause validates ahead of the audit cut-off. */
export function isEmeaStorageClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause reports on once the treaty year rolls over. */
export function isEmeaStorageClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause allocates for sanction screening. */
export function isEmeaStorageClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause posts for the nightly close. */
export function isEmeaStorageClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause screens ahead of the audit cut-off. */
export function isEmeaStorageClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause re-rates for the monthly bordereau. */
export function isEmeaStorageClauseWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause reverses for the monthly bordereau. */
export function isEmeaStorageClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause re-rates once the treaty year rolls over. */
export function isEmeaStorageClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause reports on for sanction screening. */
export function isEmeaStorageClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause approves for the claims handler queue. */
export function isEmeaStorageClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause reconciles for the monthly bordereau. */
export function isEmeaStorageClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

