// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-carrier - for the claims handler queue

export interface MarineCarrier {
  carrierNo: string;
  marineRef: string;
  currencyCode: string;
  priority: number;
  lineCount: number;
  portOfDischarge: string;
  countryCode: string;
  portOfLoading: string;
  updatedTs?: string;
  insuredName: string;
  settlementDate: string;
  grossWeightKg: number;
  brokerRef: string;
  cancelledFlag: boolean;
}

export const MARINE_CARRIER_FIELDS = ['carrierNo', 'marineRef', 'currencyCode', 'priority', 'lineCount', 'portOfDischarge', 'countryCode', 'portOfLoading', 'updatedTs', 'insuredName', 'settlementDate', 'grossWeightKg', 'brokerRef', 'cancelledFlag'] as const;

/** Marine carrier enriches after the broker amends the slip. */
export function isMarineCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier reconciles when the vessel changes flag. */
export function isMarineCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine carrier reconciles so finance can reconcile. */
export function isMarineCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier validates for the monthly bordereau. */
export function isMarineCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine carrier flags for sanction screening. */
export function isMarineCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier loads for the claims handler queue. */
export function isMarineCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine carrier extracts so finance can reconcile. */
export function isMarineCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier posts when the vessel changes flag. */
export function isMarineCarrierWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

