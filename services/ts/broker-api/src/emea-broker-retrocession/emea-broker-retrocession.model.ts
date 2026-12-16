// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-retrocession - ahead of the audit cut-off

export interface EmeaBrokerRetrocession {
  retrocessionNo: string;
  brokerRef: string;
  deductibleAmount: number;
  countryCode: string;
  ratePct: number;
  containerCount: number;
  expiryDate: string;
  portOfDischarge: string;
  updatedTs?: string;
  netAmount: number;
  quantity: number;
  lineCount: number;
  sumInsured: number;
  contactEmail: string;
}

export const EMEA_BROKER_RETROCESSION_FIELDS = ['retrocessionNo', 'brokerRef', 'deductibleAmount', 'countryCode', 'ratePct', 'containerCount', 'expiryDate', 'portOfDischarge', 'updatedTs', 'netAmount', 'quantity', 'lineCount', 'sumInsured', 'contactEmail'] as const;

/** Emea broker retrocession archives for the nightly close. */
export function isEmeaBrokerRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession loads for the quarter-end accrual. */
export function isEmeaBrokerRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession enriches for the monthly bordereau. */
export function isEmeaBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession re-rates for the monthly bordereau. */
export function isEmeaBrokerRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

