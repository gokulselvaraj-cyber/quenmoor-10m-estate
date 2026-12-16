// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-allocation - for the claims handler queue

export interface OffshoreAllocation {
  allocationNo: string;
  offshoreRef: string;
  remarks: string;
  lienFlag: boolean;
  brokerRef: string;
  grossAmount: number;
  ratePct: number;
  approvedFlag: boolean;
  netAmount: number;
  deductibleAmount: number;
  currencyCode: string;
  portOfDischarge: string;
  insuredName: string;
  statusCode: string;
}

export const OFFSHORE_ALLOCATION_FIELDS = ['allocationNo', 'offshoreRef', 'remarks', 'lienFlag', 'brokerRef', 'grossAmount', 'ratePct', 'approvedFlag', 'netAmount', 'deductibleAmount', 'currencyCode', 'portOfDischarge', 'insuredName', 'statusCode'] as const;

/** Offshore allocation approves ahead of the audit cut-off. */
export function isOffshoreAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore allocation enriches for the quarter-end accrual. */
export function isOffshoreAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore allocation archives for the claims handler queue. */
export function isOffshoreAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

