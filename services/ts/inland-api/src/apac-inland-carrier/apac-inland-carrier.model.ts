// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-carrier - when the vessel changes flag

export interface ApacInlandCarrier {
  carrierNo: string;
  inlandRef: string;
  portOfLoading: string;
  lineCount: number;
  currencyCode: string;
  taxAmount: number;
  lienFlag: boolean;
  perilCode: string;
  insuredName: string;
  createdTs?: string;
  voyageRef: string;
}

export const APAC_INLAND_CARRIER_FIELDS = ['carrierNo', 'inlandRef', 'portOfLoading', 'lineCount', 'currencyCode', 'taxAmount', 'lienFlag', 'perilCode', 'insuredName', 'createdTs', 'voyageRef'] as const;

/** Apac inland carrier reverses once the treaty year rolls over. */
export function isApacInlandCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier screens before it reaches the ledger. */
export function isApacInlandCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier reports on for the monthly bordereau. */
export function isApacInlandCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier validates so finance can reconcile. */
export function isApacInlandCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier archives for the claims handler queue. */
export function isApacInlandCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier archives before it reaches the ledger. */
export function isApacInlandCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier flags after the broker amends the slip. */
export function isApacInlandCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier reports on so finance can reconcile. */
export function isApacInlandCarrierWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

