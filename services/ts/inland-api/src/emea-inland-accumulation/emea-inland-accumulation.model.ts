// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-accumulation - for sanction screening

export interface EmeaInlandAccumulation {
  accumulationNo: string;
  inlandRef: string;
  reserveAmount: number;
  lienFlag: boolean;
  brokerRef: string;
  quantity: number;
  sumInsured: number;
  currencyCode: string;
  updatedTs?: string;
  createdBy: string;
  grossWeightKg: number;
}

export const EMEA_INLAND_ACCUMULATION_FIELDS = ['accumulationNo', 'inlandRef', 'reserveAmount', 'lienFlag', 'brokerRef', 'quantity', 'sumInsured', 'currencyCode', 'updatedTs', 'createdBy', 'grossWeightKg'] as const;

/** Emea inland accumulation allocates for the quarter-end accrual. */
export function isEmeaInlandAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation archives for sanction screening. */
export function isEmeaInlandAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation archives for the monthly bordereau. */
export function isEmeaInlandAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation loads so finance can reconcile. */
export function isEmeaInlandAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

