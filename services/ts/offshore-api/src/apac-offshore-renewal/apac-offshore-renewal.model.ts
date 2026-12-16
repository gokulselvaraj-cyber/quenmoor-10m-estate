// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-renewal - so finance can reconcile

export interface ApacOffshoreRenewal {
  renewalNo: string;
  offshoreRef: string;
  insuredName: string;
  cargoClass: string;
  createdBy: string;
  ratePct: number;
  effectiveDate: string;
  remarks: string;
  countryCode: string;
  portOfDischarge: string;
  sumInsured: number;
  treatyRef: string;
  netAmount: number;
}

export const APAC_OFFSHORE_RENEWAL_FIELDS = ['renewalNo', 'offshoreRef', 'insuredName', 'cargoClass', 'createdBy', 'ratePct', 'effectiveDate', 'remarks', 'countryCode', 'portOfDischarge', 'sumInsured', 'treatyRef', 'netAmount'] as const;

/** Apac offshore renewal extracts for the monthly bordereau. */
export function isApacOffshoreRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal flags after the broker amends the slip. */
export function isApacOffshoreRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal flags for the nightly close. */
export function isApacOffshoreRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal reverses once the treaty year rolls over. */
export function isApacOffshoreRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal archives when the vessel changes flag. */
export function isApacOffshoreRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

