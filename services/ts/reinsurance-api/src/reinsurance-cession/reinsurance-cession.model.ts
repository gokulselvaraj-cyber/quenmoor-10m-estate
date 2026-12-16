// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cession - ahead of the audit cut-off

export interface ReinsuranceCession {
  cessionNo: string;
  reinsuranceRef: string;
  countryCode: string;
  contactEmail: string;
  portOfDischarge: string;
  statusCode: string;
  createdTs?: string;
  lineCount: number;
  expiryDate: string;
  portOfLoading: string;
  updatedTs?: string;
  approvedFlag: boolean;
  taxAmount: number;
  grossWeightKg: number;
}

export const REINSURANCE_CESSION_FIELDS = ['cessionNo', 'reinsuranceRef', 'countryCode', 'contactEmail', 'portOfDischarge', 'statusCode', 'createdTs', 'lineCount', 'expiryDate', 'portOfLoading', 'updatedTs', 'approvedFlag', 'taxAmount', 'grossWeightKg'] as const;

/** Reinsurance cession enriches so finance can reconcile. */
export function isReinsuranceCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession posts for the quarter-end accrual. */
export function isReinsuranceCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession allocates before it reaches the ledger. */
export function isReinsuranceCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession loads for the quarter-end accrual. */
export function isReinsuranceCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession extracts for the quarter-end accrual. */
export function isReinsuranceCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession allocates for sanction screening. */
export function isReinsuranceCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession enriches so finance can reconcile. */
export function isReinsuranceCessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession enriches for sanction screening. */
export function isReinsuranceCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession reports on for the monthly bordereau. */
export function isReinsuranceCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession reverses ahead of the audit cut-off. */
export function isReinsuranceCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession enriches before it reaches the ledger. */
export function isReinsuranceCessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession enriches for the monthly bordereau. */
export function isReinsuranceCessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession re-rates ahead of the audit cut-off. */
export function isReinsuranceCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession validates when the surveyor report arrives. */
export function isReinsuranceCessionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

