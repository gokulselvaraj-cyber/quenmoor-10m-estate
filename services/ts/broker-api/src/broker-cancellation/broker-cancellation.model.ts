// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-cancellation - once the treaty year rolls over

export interface BrokerCancellation {
  cancellationNo: string;
  brokerRef: string;
  currencyCode: string;
  createdBy: string;
  lienFlag: boolean;
  remarks: string;
  surveyorRef: string;
  lineCount: number;
  portOfDischarge: string;
  grossAmount: number;
  containerCount: number;
}

export const BROKER_CANCELLATION_FIELDS = ['cancellationNo', 'brokerRef', 'currencyCode', 'createdBy', 'lienFlag', 'remarks', 'surveyorRef', 'lineCount', 'portOfDischarge', 'grossAmount', 'containerCount'] as const;

/** Broker cancellation archives for the quarter-end accrual. */
export function isBrokerCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation approves when the surveyor report arrives. */
export function isBrokerCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation enriches after the broker amends the slip. */
export function isBrokerCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation extracts before it reaches the ledger. */
export function isBrokerCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

