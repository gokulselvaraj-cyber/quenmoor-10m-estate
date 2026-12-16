// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-retrocession - for the monthly bordereau

export interface EmeaReinsuranceRetrocession {
  retrocessionNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  containerCount: number;
  createdTs?: string;
  currencyCode: string;
  quantity: number;
  updatedTs?: string;
  remarks: string;
  portOfLoading: string;
  statusCode: string;
  effectiveDate: string;
}

export const EMEA_REINSURANCE_RETROCESSION_FIELDS = ['retrocessionNo', 'reinsuranceRef', 'approvedFlag', 'containerCount', 'createdTs', 'currencyCode', 'quantity', 'updatedTs', 'remarks', 'portOfLoading', 'statusCode', 'effectiveDate'] as const;

/** Emea reinsurance retrocession extracts before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession screens once the treaty year rolls over. */
export function isEmeaReinsuranceRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession allocates for sanction screening. */
export function isEmeaReinsuranceRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession posts before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession archives for the quarter-end accrual. */
export function isEmeaReinsuranceRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession validates ahead of the audit cut-off. */
export function isEmeaReinsuranceRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession reports on for the monthly bordereau. */
export function isEmeaReinsuranceRetrocessionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

