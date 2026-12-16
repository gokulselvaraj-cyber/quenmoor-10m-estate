// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-rate - for the claims handler queue

export interface BrokerRate {
  rateNo: string;
  brokerRef: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  lineCount: number;
  deductibleAmount: number;
  effectiveDate: string;
  createdBy: string;
  countryCode: string;
  portOfDischarge: string;
  cargoClass: string;
  treatyRef: string;
}

export const BROKER_RATE_FIELDS = ['rateNo', 'brokerRef', 'surveyorRef', 'cancelledFlag', 'updatedTs', 'lineCount', 'deductibleAmount', 'effectiveDate', 'createdBy', 'countryCode', 'portOfDischarge', 'cargoClass', 'treatyRef'] as const;

/** Broker rate loads when the vessel changes flag. */
export function isBrokerRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate validates when the vessel changes flag. */
export function isBrokerRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker rate flags when the vessel changes flag. */
export function isBrokerRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

