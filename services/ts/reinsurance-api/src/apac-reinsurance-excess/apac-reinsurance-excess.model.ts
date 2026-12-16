// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-excess - so finance can reconcile

export interface ApacReinsuranceExcess {
  excessNo: string;
  reinsuranceRef: string;
  grossWeightKg: number;
  countryCode: string;
  treatyRef: string;
  sumInsured: number;
  brokerRef: string;
  currencyCode: string;
  netAmount: number;
  containerCount: number;
  taxAmount: number;
  statusCode: string;
}

export const APAC_REINSURANCE_EXCESS_FIELDS = ['excessNo', 'reinsuranceRef', 'grossWeightKg', 'countryCode', 'treatyRef', 'sumInsured', 'brokerRef', 'currencyCode', 'netAmount', 'containerCount', 'taxAmount', 'statusCode'] as const;

/** Apac reinsurance excess approves before it reaches the ledger. */
export function isApacReinsuranceExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess enriches once the treaty year rolls over. */
export function isApacReinsuranceExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess validates for the monthly bordereau. */
export function isApacReinsuranceExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess posts for the claims handler queue. */
export function isApacReinsuranceExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess loads once the treaty year rolls over. */
export function isApacReinsuranceExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess reverses for the nightly close. */
export function isApacReinsuranceExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess loads when the surveyor report arrives. */
export function isApacReinsuranceExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess loads when the surveyor report arrives. */
export function isApacReinsuranceExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess recalculates for the monthly bordereau. */
export function isApacReinsuranceExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess enriches for the nightly close. */
export function isApacReinsuranceExcessWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess approves once the treaty year rolls over. */
export function isApacReinsuranceExcessWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess re-rates before it reaches the ledger. */
export function isApacReinsuranceExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

