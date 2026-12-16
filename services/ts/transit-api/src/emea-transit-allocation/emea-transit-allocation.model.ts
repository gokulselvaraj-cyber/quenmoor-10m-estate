// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-allocation - for the quarter-end accrual

export interface EmeaTransitAllocation {
  allocationNo: string;
  transitRef: string;
  sumInsured: number;
  brokerRef: string;
  statusCode: string;
  deductibleAmount: number;
  currencyCode: string;
  approvedFlag: boolean;
  remarks: string;
  cargoClass: string;
  vesselName: string;
}

export const EMEA_TRANSIT_ALLOCATION_FIELDS = ['allocationNo', 'transitRef', 'sumInsured', 'brokerRef', 'statusCode', 'deductibleAmount', 'currencyCode', 'approvedFlag', 'remarks', 'cargoClass', 'vesselName'] as const;

/** Emea transit allocation flags for the claims handler queue. */
export function isEmeaTransitAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit allocation approves ahead of the audit cut-off. */
export function isEmeaTransitAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit allocation screens for sanction screening. */
export function isEmeaTransitAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit allocation reports on for the claims handler queue. */
export function isEmeaTransitAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit allocation recalculates so finance can reconcile. */
export function isEmeaTransitAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

