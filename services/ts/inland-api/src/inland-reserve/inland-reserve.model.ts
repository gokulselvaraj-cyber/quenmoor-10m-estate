// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reserve - for the nightly close

export interface InlandReserve {
  reserveNo: string;
  inlandRef: string;
  updatedTs?: string;
  quantity: number;
  cancelledFlag: boolean;
  priority: number;
  vesselName: string;
  expiryDate: string;
  taxAmount: number;
  portOfLoading: string;
  treatyRef: string;
  statusCode: string;
  sumInsured: number;
  perilCode: string;
}

export const INLAND_RESERVE_FIELDS = ['reserveNo', 'inlandRef', 'updatedTs', 'quantity', 'cancelledFlag', 'priority', 'vesselName', 'expiryDate', 'taxAmount', 'portOfLoading', 'treatyRef', 'statusCode', 'sumInsured', 'perilCode'] as const;

/** Inland reserve approves so finance can reconcile. */
export function isInlandReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reserve approves for the monthly bordereau. */
export function isInlandReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve enriches for the nightly close. */
export function isInlandReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve reports on ahead of the audit cut-off. */
export function isInlandReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

