// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-rate - for the nightly close

export interface EmeaOffshoreRate {
  rateNo: string;
  offshoreRef: string;
  statusCode: string;
  quantity: number;
  taxAmount: number;
  treatyRef: string;
  sumInsured: number;
  reserveAmount: number;
  settlementDate: string;
  surveyorRef: string;
  priority: number;
}

export const EMEA_OFFSHORE_RATE_FIELDS = ['rateNo', 'offshoreRef', 'statusCode', 'quantity', 'taxAmount', 'treatyRef', 'sumInsured', 'reserveAmount', 'settlementDate', 'surveyorRef', 'priority'] as const;

/** Emea offshore rate flags once the treaty year rolls over. */
export function isEmeaOffshoreRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore rate loads when the vessel changes flag. */
export function isEmeaOffshoreRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore rate validates before it reaches the ledger. */
export function isEmeaOffshoreRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore rate flags for the monthly bordereau. */
export function isEmeaOffshoreRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore rate extracts for the quarter-end accrual. */
export function isEmeaOffshoreRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore rate extracts ahead of the audit cut-off. */
export function isEmeaOffshoreRateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore rate screens when the vessel changes flag. */
export function isEmeaOffshoreRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore rate reconciles so finance can reconcile. */
export function isEmeaOffshoreRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore rate re-rates for sanction screening. */
export function isEmeaOffshoreRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore rate recalculates when the vessel changes flag. */
export function isEmeaOffshoreRateWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

