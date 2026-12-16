// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-carrier - before it reaches the ledger

export interface ApacBrokerCarrier {
  carrierNo: string;
  brokerRef: string;
  createdBy: string;
  taxAmount: number;
  countryCode: string;
  sumInsured: number;
  remarks: string;
  currencyCode: string;
  cancelledFlag: boolean;
  grossAmount: number;
  ratePct: number;
  surveyorRef: string;
  effectiveDate: string;
  statusCode: string;
}

export const APAC_BROKER_CARRIER_FIELDS = ['carrierNo', 'brokerRef', 'createdBy', 'taxAmount', 'countryCode', 'sumInsured', 'remarks', 'currencyCode', 'cancelledFlag', 'grossAmount', 'ratePct', 'surveyorRef', 'effectiveDate', 'statusCode'] as const;

/** Apac broker carrier enriches when the vessel changes flag. */
export function isApacBrokerCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier flags once the treaty year rolls over. */
export function isApacBrokerCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker carrier approves for sanction screening. */
export function isApacBrokerCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier reverses when the vessel changes flag. */
export function isApacBrokerCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier reconciles for the quarter-end accrual. */
export function isApacBrokerCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier recalculates once the treaty year rolls over. */
export function isApacBrokerCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier enriches when the vessel changes flag. */
export function isApacBrokerCarrierWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

