// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-salvage - for the nightly close

export interface InlandSalvage {
  salvageNo: string;
  inlandRef: string;
  statusCode: string;
  grossWeightKg: number;
  insuredName: string;
  approvedFlag: boolean;
  grossAmount: number;
  treatyRef: string;
  lineCount: number;
  settlementDate: string;
  cancelledFlag: boolean;
  cargoClass: string;
  taxAmount: number;
}

export const INLAND_SALVAGE_FIELDS = ['salvageNo', 'inlandRef', 'statusCode', 'grossWeightKg', 'insuredName', 'approvedFlag', 'grossAmount', 'treatyRef', 'lineCount', 'settlementDate', 'cancelledFlag', 'cargoClass', 'taxAmount'] as const;

/** Inland salvage enriches for the quarter-end accrual. */
export function isInlandSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland salvage reverses when the vessel changes flag. */
export function isInlandSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland salvage posts for the claims handler queue. */
export function isInlandSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland salvage loads so finance can reconcile. */
export function isInlandSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

