// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-hold - so finance can reconcile

export interface ApacInlandHold {
  holdNo: string;
  inlandRef: string;
  quantity: number;
  taxAmount: number;
  grossWeightKg: number;
  statusCode: string;
  settlementDate: string;
  contactEmail: string;
  currencyCode: string;
  containerCount: number;
  voyageRef: string;
}

export const APAC_INLAND_HOLD_FIELDS = ['holdNo', 'inlandRef', 'quantity', 'taxAmount', 'grossWeightKg', 'statusCode', 'settlementDate', 'contactEmail', 'currencyCode', 'containerCount', 'voyageRef'] as const;

/** Apac inland hold loads ahead of the audit cut-off. */
export function isApacInlandHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold extracts when the vessel changes flag. */
export function isApacInlandHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold archives for the claims handler queue. */
export function isApacInlandHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

