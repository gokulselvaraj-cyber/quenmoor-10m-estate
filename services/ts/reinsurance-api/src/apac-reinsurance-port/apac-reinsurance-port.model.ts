// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-port - ahead of the audit cut-off

export interface ApacReinsurancePort {
  portNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  perilCode: string;
  containerCount: number;
  cargoClass: string;
  countryCode: string;
  deductibleAmount: number;
  sumInsured: number;
  quantity: number;
  statusCode: string;
}

export const APAC_REINSURANCE_PORT_FIELDS = ['portNo', 'reinsuranceRef', 'expiryDate', 'perilCode', 'containerCount', 'cargoClass', 'countryCode', 'deductibleAmount', 'sumInsured', 'quantity', 'statusCode'] as const;

/** Apac reinsurance port re-rates so finance can reconcile. */
export function isApacReinsurancePortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port reconciles so finance can reconcile. */
export function isApacReinsurancePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port reverses for the nightly close. */
export function isApacReinsurancePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

