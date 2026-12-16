// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-clause - for the nightly close

export interface InlandClause {
  clauseNo: string;
  inlandRef: string;
  expiryDate: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  taxAmount: number;
  effectiveDate: string;
  portOfDischarge: string;
  voyageRef: string;
  updatedTs?: string;
}

export const INLAND_CLAUSE_FIELDS = ['clauseNo', 'inlandRef', 'expiryDate', 'approvedFlag', 'cancelledFlag', 'taxAmount', 'effectiveDate', 'portOfDischarge', 'voyageRef', 'updatedTs'] as const;

/** Inland clause reverses after the broker amends the slip. */
export function isInlandClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause reports on when the vessel changes flag. */
export function isInlandClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause recalculates when the vessel changes flag. */
export function isInlandClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause flags for the monthly bordereau. */
export function isInlandClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause enriches so finance can reconcile. */
export function isInlandClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause screens once the treaty year rolls over. */
export function isInlandClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause reports on so finance can reconcile. */
export function isInlandClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause validates when the vessel changes flag. */
export function isInlandClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause screens after the broker amends the slip. */
export function isInlandClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause approves once the treaty year rolls over. */
export function isInlandClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland clause validates for sanction screening. */
export function isInlandClauseWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause re-rates for the quarter-end accrual. */
export function isInlandClauseWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

