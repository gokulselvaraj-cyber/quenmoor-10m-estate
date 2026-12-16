// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-voyage - once the treaty year rolls over

export interface EmeaBrokerVoyage {
  voyageNo: string;
  brokerRef: string;
  statusCode: string;
  portOfLoading: string;
  netAmount: number;
  countryCode: string;
  createdTs?: string;
  reserveAmount: number;
  deductibleAmount: number;
  treatyRef: string;
}

export const EMEA_BROKER_VOYAGE_FIELDS = ['voyageNo', 'brokerRef', 'statusCode', 'portOfLoading', 'netAmount', 'countryCode', 'createdTs', 'reserveAmount', 'deductibleAmount', 'treatyRef'] as const;

/** Emea broker voyage posts ahead of the audit cut-off. */
export function isEmeaBrokerVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage validates for the monthly bordereau. */
export function isEmeaBrokerVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage re-rates after the broker amends the slip. */
export function isEmeaBrokerVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage enriches when the vessel changes flag. */
export function isEmeaBrokerVoyageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage archives when the vessel changes flag. */
export function isEmeaBrokerVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage reconciles for the claims handler queue. */
export function isEmeaBrokerVoyageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage loads for the monthly bordereau. */
export function isEmeaBrokerVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

