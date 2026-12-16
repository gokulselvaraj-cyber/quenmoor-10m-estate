// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-treaty - once the treaty year rolls over

export interface ApacMarineTreaty {
  treatyNo: string;
  marineRef: string;
  countryCode: string;
  perilCode: string;
  currencyCode: string;
  statusCode: string;
  reserveAmount: number;
  remarks: string;
  lienFlag: boolean;
}

export const APAC_MARINE_TREATY_FIELDS = ['treatyNo', 'marineRef', 'countryCode', 'perilCode', 'currencyCode', 'statusCode', 'reserveAmount', 'remarks', 'lienFlag'] as const;

/** Apac marine treaty approves when the surveyor report arrives. */
export function isApacMarineTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty flags for the quarter-end accrual. */
export function isApacMarineTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine treaty archives so finance can reconcile. */
export function isApacMarineTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty recalculates for the quarter-end accrual. */
export function isApacMarineTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty screens when the vessel changes flag. */
export function isApacMarineTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty reverses for the claims handler queue. */
export function isApacMarineTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty validates once the treaty year rolls over. */
export function isApacMarineTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

