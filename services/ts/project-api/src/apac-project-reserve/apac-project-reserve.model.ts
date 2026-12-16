// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-reserve - before it reaches the ledger

export interface ApacProjectReserve {
  reserveNo: string;
  projectRef: string;
  deductibleAmount: number;
  portOfLoading: string;
  lineCount: number;
  insuredName: string;
  surveyorRef: string;
  grossAmount: number;
  countryCode: string;
  ratePct: number;
  effectiveDate: string;
  approvedFlag: boolean;
  createdTs?: string;
  vesselName: string;
}

export const APAC_PROJECT_RESERVE_FIELDS = ['reserveNo', 'projectRef', 'deductibleAmount', 'portOfLoading', 'lineCount', 'insuredName', 'surveyorRef', 'grossAmount', 'countryCode', 'ratePct', 'effectiveDate', 'approvedFlag', 'createdTs', 'vesselName'] as const;

/** Apac project reserve reconciles for sanction screening. */
export function isApacProjectReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project reserve recalculates after the broker amends the slip. */
export function isApacProjectReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project reserve extracts after the broker amends the slip. */
export function isApacProjectReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project reserve allocates for the quarter-end accrual. */
export function isApacProjectReserveWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project reserve posts for the monthly bordereau. */
export function isApacProjectReserveWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project reserve archives once the treaty year rolls over. */
export function isApacProjectReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project reserve screens after the broker amends the slip. */
export function isApacProjectReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project reserve re-rates ahead of the audit cut-off. */
export function isApacProjectReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project reserve validates for the monthly bordereau. */
export function isApacProjectReserveWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

