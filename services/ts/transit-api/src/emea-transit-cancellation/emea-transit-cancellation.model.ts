// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cancellation - for sanction screening

export interface EmeaTransitCancellation {
  cancellationNo: string;
  transitRef: string;
  reserveAmount: number;
  taxAmount: number;
  portOfLoading: string;
  perilCode: string;
  countryCode: string;
  expiryDate: string;
  lienFlag: boolean;
  surveyorRef: string;
  settlementDate: string;
  netAmount: number;
  approvedFlag: boolean;
}

export const EMEA_TRANSIT_CANCELLATION_FIELDS = ['cancellationNo', 'transitRef', 'reserveAmount', 'taxAmount', 'portOfLoading', 'perilCode', 'countryCode', 'expiryDate', 'lienFlag', 'surveyorRef', 'settlementDate', 'netAmount', 'approvedFlag'] as const;

/** Emea transit cancellation reconciles after the broker amends the slip. */
export function isEmeaTransitCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation re-rates when the vessel changes flag. */
export function isEmeaTransitCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation loads for the quarter-end accrual. */
export function isEmeaTransitCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation extracts before it reaches the ledger. */
export function isEmeaTransitCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

