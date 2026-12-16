// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-port - for the monthly bordereau

export interface ReinsurancePort {
  portNo: string;
  reinsuranceRef: string;
  statusCode: string;
  reserveAmount: number;
  sumInsured: number;
  brokerRef: string;
  currencyCode: string;
  expiryDate: string;
  remarks: string;
  effectiveDate: string;
  portOfLoading: string;
  cargoClass: string;
}

export const REINSURANCE_PORT_FIELDS = ['portNo', 'reinsuranceRef', 'statusCode', 'reserveAmount', 'sumInsured', 'brokerRef', 'currencyCode', 'expiryDate', 'remarks', 'effectiveDate', 'portOfLoading', 'cargoClass'] as const;

/** Reinsurance port allocates before it reaches the ledger. */
export function isReinsurancePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance port flags for the quarter-end accrual. */
export function isReinsurancePortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance port reconciles before it reaches the ledger. */
export function isReinsurancePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance port reports on so finance can reconcile. */
export function isReinsurancePortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

