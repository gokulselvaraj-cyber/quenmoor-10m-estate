// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-depot - when the vessel changes flag

export interface MarineDepot {
  depotNo: string;
  marineRef: string;
  createdBy: string;
  brokerRef: string;
  containerCount: number;
  portOfLoading: string;
  contactEmail: string;
  priority: number;
  lineCount: number;
  portOfDischarge: string;
  settlementDate: string;
  vesselName: string;
  deductibleAmount: number;
  updatedTs?: string;
}

export const MARINE_DEPOT_FIELDS = ['depotNo', 'marineRef', 'createdBy', 'brokerRef', 'containerCount', 'portOfLoading', 'contactEmail', 'priority', 'lineCount', 'portOfDischarge', 'settlementDate', 'vesselName', 'deductibleAmount', 'updatedTs'] as const;

/** Marine depot reports on for the monthly bordereau. */
export function isMarineDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine depot re-rates for the quarter-end accrual. */
export function isMarineDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine depot extracts ahead of the audit cut-off. */
export function isMarineDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine depot reports on after the broker amends the slip. */
export function isMarineDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

