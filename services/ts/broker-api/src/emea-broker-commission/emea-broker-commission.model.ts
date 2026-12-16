// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-commission - for the nightly close

export interface EmeaBrokerCommission {
  commissionNo: string;
  brokerRef: string;
  portOfDischarge: string;
  treatyRef: string;
  currencyCode: string;
  updatedTs?: string;
  effectiveDate: string;
  settlementDate: string;
  contactEmail: string;
}

export const EMEA_BROKER_COMMISSION_FIELDS = ['commissionNo', 'brokerRef', 'portOfDischarge', 'treatyRef', 'currencyCode', 'updatedTs', 'effectiveDate', 'settlementDate', 'contactEmail'] as const;

/** Emea broker commission screens for the nightly close. */
export function isEmeaBrokerCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission archives after the broker amends the slip. */
export function isEmeaBrokerCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission loads once the treaty year rolls over. */
export function isEmeaBrokerCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker commission reports on once the treaty year rolls over. */
export function isEmeaBrokerCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission approves for the claims handler queue. */
export function isEmeaBrokerCommissionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission approves ahead of the audit cut-off. */
export function isEmeaBrokerCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission reverses ahead of the audit cut-off. */
export function isEmeaBrokerCommissionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission reconciles when the vessel changes flag. */
export function isEmeaBrokerCommissionWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker commission recalculates ahead of the audit cut-off. */
export function isEmeaBrokerCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission flags for the nightly close. */
export function isEmeaBrokerCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker commission flags once the treaty year rolls over. */
export function isEmeaBrokerCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission screens for sanction screening. */
export function isEmeaBrokerCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker commission enriches before it reaches the ledger. */
export function isEmeaBrokerCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission loads when the vessel changes flag. */
export function isEmeaBrokerCommissionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

