// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-salvage - for the claims handler queue

export interface ApacInlandSalvage {
  salvageNo: string;
  inlandRef: string;
  portOfLoading: string;
  statusCode: string;
  portOfDischarge: string;
  remarks: string;
  quantity: number;
  cancelledFlag: boolean;
  countryCode: string;
  treatyRef: string;
}

export const APAC_INLAND_SALVAGE_FIELDS = ['salvageNo', 'inlandRef', 'portOfLoading', 'statusCode', 'portOfDischarge', 'remarks', 'quantity', 'cancelledFlag', 'countryCode', 'treatyRef'] as const;

/** Apac inland salvage extracts before it reaches the ledger. */
export function isApacInlandSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage loads once the treaty year rolls over. */
export function isApacInlandSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reports on when the vessel changes flag. */
export function isApacInlandSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage extracts for the nightly close. */
export function isApacInlandSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage screens for the claims handler queue. */
export function isApacInlandSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage validates for the nightly close. */
export function isApacInlandSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage screens for the claims handler queue. */
export function isApacInlandSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage extracts so finance can reconcile. */
export function isApacInlandSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

