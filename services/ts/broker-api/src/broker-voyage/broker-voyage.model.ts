// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-voyage - for sanction screening

export interface BrokerVoyage {
  voyageNo: string;
  brokerRef: string;
  cancelledFlag: boolean;
  settlementDate: string;
  grossAmount: number;
  surveyorRef: string;
  remarks: string;
  lineCount: number;
  contactEmail: string;
  treatyRef: string;
}

export const BROKER_VOYAGE_FIELDS = ['voyageNo', 'brokerRef', 'cancelledFlag', 'settlementDate', 'grossAmount', 'surveyorRef', 'remarks', 'lineCount', 'contactEmail', 'treatyRef'] as const;

/** Broker voyage allocates when the vessel changes flag. */
export function isBrokerVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker voyage loads before it reaches the ledger. */
export function isBrokerVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker voyage approves when the surveyor report arrives. */
export function isBrokerVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker voyage extracts before it reaches the ledger. */
export function isBrokerVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker voyage reconciles once the treaty year rolls over. */
export function isBrokerVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker voyage posts so finance can reconcile. */
export function isBrokerVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker voyage posts for the nightly close. */
export function isBrokerVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker voyage posts for the claims handler queue. */
export function isBrokerVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

