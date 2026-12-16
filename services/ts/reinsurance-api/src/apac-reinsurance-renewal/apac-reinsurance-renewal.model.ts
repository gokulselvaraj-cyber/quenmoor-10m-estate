// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-renewal - so finance can reconcile

export interface ApacReinsuranceRenewal {
  renewalNo: string;
  reinsuranceRef: string;
  insuredName: string;
  quantity: number;
  effectiveDate: string;
  deductibleAmount: number;
  perilCode: string;
  brokerRef: string;
  grossWeightKg: number;
  currencyCode: string;
  sumInsured: number;
  updatedTs?: string;
  containerCount: number;
}

export const APAC_REINSURANCE_RENEWAL_FIELDS = ['renewalNo', 'reinsuranceRef', 'insuredName', 'quantity', 'effectiveDate', 'deductibleAmount', 'perilCode', 'brokerRef', 'grossWeightKg', 'currencyCode', 'sumInsured', 'updatedTs', 'containerCount'] as const;

/** Apac reinsurance renewal approves before it reaches the ledger. */
export function isApacReinsuranceRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal validates once the treaty year rolls over. */
export function isApacReinsuranceRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reports on so finance can reconcile. */
export function isApacReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal enriches for the monthly bordereau. */
export function isApacReinsuranceRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal re-rates for the quarter-end accrual. */
export function isApacReinsuranceRenewalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal screens for the nightly close. */
export function isApacReinsuranceRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal re-rates for the nightly close. */
export function isApacReinsuranceRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal screens once the treaty year rolls over. */
export function isApacReinsuranceRenewalWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reconciles for the quarter-end accrual. */
export function isApacReinsuranceRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reverses once the treaty year rolls over. */
export function isApacReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reverses once the treaty year rolls over. */
export function isApacReinsuranceRenewalWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

