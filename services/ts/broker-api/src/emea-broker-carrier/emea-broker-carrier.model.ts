// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-carrier - ahead of the audit cut-off

export interface EmeaBrokerCarrier {
  carrierNo: string;
  brokerRef: string;
  countryCode: string;
  contactEmail: string;
  taxAmount: number;
  approvedFlag: boolean;
  portOfLoading: string;
  settlementDate: string;
  grossAmount: number;
  surveyorRef: string;
  effectiveDate: string;
  insuredName: string;
}

export const EMEA_BROKER_CARRIER_FIELDS = ['carrierNo', 'brokerRef', 'countryCode', 'contactEmail', 'taxAmount', 'approvedFlag', 'portOfLoading', 'settlementDate', 'grossAmount', 'surveyorRef', 'effectiveDate', 'insuredName'] as const;

/** Emea broker carrier reports on ahead of the audit cut-off. */
export function isEmeaBrokerCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates for the claims handler queue. */
export function isEmeaBrokerCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier reverses ahead of the audit cut-off. */
export function isEmeaBrokerCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates for the nightly close. */
export function isEmeaBrokerCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates after the broker amends the slip. */
export function isEmeaBrokerCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier posts once the treaty year rolls over. */
export function isEmeaBrokerCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier reverses so finance can reconcile. */
export function isEmeaBrokerCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier extracts for the monthly bordereau. */
export function isEmeaBrokerCarrierWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier flags for sanction screening. */
export function isEmeaBrokerCarrierWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier approves so finance can reconcile. */
export function isEmeaBrokerCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier posts for sanction screening. */
export function isEmeaBrokerCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier loads when the vessel changes flag. */
export function isEmeaBrokerCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier reverses before it reaches the ledger. */
export function isEmeaBrokerCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier loads for sanction screening. */
export function isEmeaBrokerCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier loads ahead of the audit cut-off. */
export function isEmeaBrokerCarrierWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

