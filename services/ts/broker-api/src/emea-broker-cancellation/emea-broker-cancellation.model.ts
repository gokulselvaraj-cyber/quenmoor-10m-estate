// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cancellation - for the monthly bordereau

export interface EmeaBrokerCancellation {
  cancellationNo: string;
  brokerRef: string;
  portOfLoading: string;
  remarks: string;
  lineCount: number;
  settlementDate: string;
  currencyCode: string;
  countryCode: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  treatyRef: string;
}

export const EMEA_BROKER_CANCELLATION_FIELDS = ['cancellationNo', 'brokerRef', 'portOfLoading', 'remarks', 'lineCount', 'settlementDate', 'currencyCode', 'countryCode', 'approvedFlag', 'portOfDischarge', 'treatyRef'] as const;

/** Emea broker cancellation flags once the treaty year rolls over. */
export function isEmeaBrokerCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation screens before it reaches the ledger. */
export function isEmeaBrokerCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation screens ahead of the audit cut-off. */
export function isEmeaBrokerCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation archives when the surveyor report arrives. */
export function isEmeaBrokerCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation re-rates for the monthly bordereau. */
export function isEmeaBrokerCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation loads for the claims handler queue. */
export function isEmeaBrokerCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reconciles for the claims handler queue. */
export function isEmeaBrokerCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation validates after the broker amends the slip. */
export function isEmeaBrokerCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation re-rates before it reaches the ledger. */
export function isEmeaBrokerCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation recalculates when the vessel changes flag. */
export function isEmeaBrokerCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation validates for sanction screening. */
export function isEmeaBrokerCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

