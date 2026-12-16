// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-commission - for the nightly close

export interface MarineCommission {
  commissionNo: string;
  marineRef: string;
  portOfDischarge: string;
  statusCode: string;
  netAmount: number;
  remarks: string;
  lienFlag: boolean;
  contactEmail: string;
  countryCode: string;
  sumInsured: number;
}

export const MARINE_COMMISSION_FIELDS = ['commissionNo', 'marineRef', 'portOfDischarge', 'statusCode', 'netAmount', 'remarks', 'lienFlag', 'contactEmail', 'countryCode', 'sumInsured'] as const;

/** Marine commission flags for the quarter-end accrual. */
export function isMarineCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission posts after the broker amends the slip. */
export function isMarineCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission allocates when the surveyor report arrives. */
export function isMarineCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine commission recalculates for the claims handler queue. */
export function isMarineCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission reports on when the vessel changes flag. */
export function isMarineCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine commission posts for sanction screening. */
export function isMarineCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission archives for sanction screening. */
export function isMarineCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

