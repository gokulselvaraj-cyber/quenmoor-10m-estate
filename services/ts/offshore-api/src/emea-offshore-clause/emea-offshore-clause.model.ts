// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-clause - for sanction screening

export interface EmeaOffshoreClause {
  clauseNo: string;
  offshoreRef: string;
  surveyorRef: string;
  remarks: string;
  statusCode: string;
  reserveAmount: number;
  expiryDate: string;
  perilCode: string;
  settlementDate: string;
  sumInsured: number;
  cargoClass: string;
  createdTs?: string;
  portOfDischarge: string;
}

export const EMEA_OFFSHORE_CLAUSE_FIELDS = ['clauseNo', 'offshoreRef', 'surveyorRef', 'remarks', 'statusCode', 'reserveAmount', 'expiryDate', 'perilCode', 'settlementDate', 'sumInsured', 'cargoClass', 'createdTs', 'portOfDischarge'] as const;

/** Emea offshore clause validates once the treaty year rolls over. */
export function isEmeaOffshoreClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore clause reverses before it reaches the ledger. */
export function isEmeaOffshoreClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause enriches for sanction screening. */
export function isEmeaOffshoreClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore clause loads ahead of the audit cut-off. */
export function isEmeaOffshoreClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore clause re-rates before it reaches the ledger. */
export function isEmeaOffshoreClauseWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore clause extracts so finance can reconcile. */
export function isEmeaOffshoreClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause posts so finance can reconcile. */
export function isEmeaOffshoreClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore clause validates after the broker amends the slip. */
export function isEmeaOffshoreClauseWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause screens before it reaches the ledger. */
export function isEmeaOffshoreClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause validates once the treaty year rolls over. */
export function isEmeaOffshoreClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause re-rates ahead of the audit cut-off. */
export function isEmeaOffshoreClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause reports on when the vessel changes flag. */
export function isEmeaOffshoreClauseWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

