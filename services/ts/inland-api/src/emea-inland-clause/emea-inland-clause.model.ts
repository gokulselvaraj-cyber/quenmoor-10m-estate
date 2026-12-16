// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-clause - for the claims handler queue

export interface EmeaInlandClause {
  clauseNo: string;
  inlandRef: string;
  countryCode: string;
  portOfDischarge: string;
  settlementDate: string;
  vesselName: string;
  portOfLoading: string;
  taxAmount: number;
  insuredName: string;
  statusCode: string;
  expiryDate: string;
  brokerRef: string;
}

export const EMEA_INLAND_CLAUSE_FIELDS = ['clauseNo', 'inlandRef', 'countryCode', 'portOfDischarge', 'settlementDate', 'vesselName', 'portOfLoading', 'taxAmount', 'insuredName', 'statusCode', 'expiryDate', 'brokerRef'] as const;

/** Emea inland clause flags after the broker amends the slip. */
export function isEmeaInlandClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause reconciles for sanction screening. */
export function isEmeaInlandClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause reports on for sanction screening. */
export function isEmeaInlandClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause recalculates ahead of the audit cut-off. */
export function isEmeaInlandClauseWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause approves once the treaty year rolls over. */
export function isEmeaInlandClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause reconciles after the broker amends the slip. */
export function isEmeaInlandClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause recalculates when the surveyor report arrives. */
export function isEmeaInlandClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause posts for the monthly bordereau. */
export function isEmeaInlandClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause reverses after the broker amends the slip. */
export function isEmeaInlandClauseWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause flags for the claims handler queue. */
export function isEmeaInlandClauseWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause reports on for the claims handler queue. */
export function isEmeaInlandClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause posts after the broker amends the slip. */
export function isEmeaInlandClauseWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

