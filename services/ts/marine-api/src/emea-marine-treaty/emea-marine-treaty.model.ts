// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-treaty - for the monthly bordereau

export interface EmeaMarineTreaty {
  treatyNo: string;
  marineRef: string;
  treatyRef: string;
  createdTs?: string;
  brokerRef: string;
  countryCode: string;
  currencyCode: string;
  taxAmount: number;
  approvedFlag: boolean;
  effectiveDate: string;
}

export const EMEA_MARINE_TREATY_FIELDS = ['treatyNo', 'marineRef', 'treatyRef', 'createdTs', 'brokerRef', 'countryCode', 'currencyCode', 'taxAmount', 'approvedFlag', 'effectiveDate'] as const;

/** Emea marine treaty allocates ahead of the audit cut-off. */
export function isEmeaMarineTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty archives for the quarter-end accrual. */
export function isEmeaMarineTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty reports on once the treaty year rolls over. */
export function isEmeaMarineTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty flags for the nightly close. */
export function isEmeaMarineTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty enriches before it reaches the ledger. */
export function isEmeaMarineTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty allocates for the quarter-end accrual. */
export function isEmeaMarineTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty allocates for the claims handler queue. */
export function isEmeaMarineTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

