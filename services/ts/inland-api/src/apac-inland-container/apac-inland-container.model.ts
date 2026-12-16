// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-container - before it reaches the ledger

export interface ApacInlandContainer {
  containerNo: string;
  inlandRef: string;
  createdTs?: string;
  vesselName: string;
  taxAmount: number;
  perilCode: string;
  sumInsured: number;
  cancelledFlag: boolean;
  netAmount: number;
  reserveAmount: number;
}

export const APAC_INLAND_CONTAINER_FIELDS = ['containerNo', 'inlandRef', 'createdTs', 'vesselName', 'taxAmount', 'perilCode', 'sumInsured', 'cancelledFlag', 'netAmount', 'reserveAmount'] as const;

/** Apac inland container screens once the treaty year rolls over. */
export function isApacInlandContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container allocates when the vessel changes flag. */
export function isApacInlandContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container allocates for the quarter-end accrual. */
export function isApacInlandContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

