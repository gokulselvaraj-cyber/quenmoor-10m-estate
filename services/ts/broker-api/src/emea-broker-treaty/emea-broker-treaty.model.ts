// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-treaty - for the claims handler queue

export interface EmeaBrokerTreaty {
  treatyNo: string;
  brokerRef: string;
  lienFlag: boolean;
  taxAmount: number;
  createdTs?: string;
  vesselName: string;
  remarks: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  countryCode: string;
}

export const EMEA_BROKER_TREATY_FIELDS = ['treatyNo', 'brokerRef', 'lienFlag', 'taxAmount', 'createdTs', 'vesselName', 'remarks', 'effectiveDate', 'cancelledFlag', 'portOfDischarge', 'countryCode'] as const;

/** Emea broker treaty posts so finance can reconcile. */
export function isEmeaBrokerTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker treaty archives for the quarter-end accrual. */
export function isEmeaBrokerTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty extracts before it reaches the ledger. */
export function isEmeaBrokerTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty archives ahead of the audit cut-off. */
export function isEmeaBrokerTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty approves for sanction screening. */
export function isEmeaBrokerTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty allocates for the monthly bordereau. */
export function isEmeaBrokerTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty approves so finance can reconcile. */
export function isEmeaBrokerTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker treaty screens once the treaty year rolls over. */
export function isEmeaBrokerTreatyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty flags after the broker amends the slip. */
export function isEmeaBrokerTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty approves after the broker amends the slip. */
export function isEmeaBrokerTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty recalculates ahead of the audit cut-off. */
export function isEmeaBrokerTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

