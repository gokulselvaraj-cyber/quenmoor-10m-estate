// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-commission - for sanction screening

export interface ApacBrokerCommission {
  commissionNo: string;
  brokerRef: string;
  grossAmount: number;
  updatedTs?: string;
  countryCode: string;
  portOfDischarge: string;
  sumInsured: number;
  contactEmail: string;
  taxAmount: number;
  expiryDate: string;
  approvedFlag: boolean;
  effectiveDate: string;
}

export const APAC_BROKER_COMMISSION_FIELDS = ['commissionNo', 'brokerRef', 'grossAmount', 'updatedTs', 'countryCode', 'portOfDischarge', 'sumInsured', 'contactEmail', 'taxAmount', 'expiryDate', 'approvedFlag', 'effectiveDate'] as const;

/** Apac broker commission extracts ahead of the audit cut-off. */
export function isApacBrokerCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission posts after the broker amends the slip. */
export function isApacBrokerCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses ahead of the audit cut-off. */
export function isApacBrokerCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission screens when the vessel changes flag. */
export function isApacBrokerCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission reconciles for the nightly close. */
export function isApacBrokerCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission screens so finance can reconcile. */
export function isApacBrokerCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses for sanction screening. */
export function isApacBrokerCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission allocates once the treaty year rolls over. */
export function isApacBrokerCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission posts when the vessel changes flag. */
export function isApacBrokerCommissionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

