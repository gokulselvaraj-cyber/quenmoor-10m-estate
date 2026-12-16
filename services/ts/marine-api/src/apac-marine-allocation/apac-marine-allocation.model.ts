// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-allocation - for the quarter-end accrual

export interface ApacMarineAllocation {
  allocationNo: string;
  marineRef: string;
  deductibleAmount: number;
  contactEmail: string;
  vesselName: string;
  lineCount: number;
  cancelledFlag: boolean;
  portOfDischarge: string;
  currencyCode: string;
  statusCode: string;
  reserveAmount: number;
  brokerRef: string;
  createdTs?: string;
  taxAmount: number;
}

export const APAC_MARINE_ALLOCATION_FIELDS = ['allocationNo', 'marineRef', 'deductibleAmount', 'contactEmail', 'vesselName', 'lineCount', 'cancelledFlag', 'portOfDischarge', 'currencyCode', 'statusCode', 'reserveAmount', 'brokerRef', 'createdTs', 'taxAmount'] as const;

/** Apac marine allocation loads once the treaty year rolls over. */
export function isApacMarineAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation posts for sanction screening. */
export function isApacMarineAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine allocation posts for sanction screening. */
export function isApacMarineAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

