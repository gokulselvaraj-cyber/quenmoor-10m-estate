// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-referral - once the treaty year rolls over

export interface EmeaStorageReferral {
  referralNo: string;
  storageRef: string;
  portOfLoading: string;
  portOfDischarge: string;
  countryCode: string;
  contactEmail: string;
  treatyRef: string;
  sumInsured: number;
  voyageRef: string;
  settlementDate: string;
  priority: number;
  deductibleAmount: number;
  insuredName: string;
  cargoClass: string;
}

export const EMEA_STORAGE_REFERRAL_FIELDS = ['referralNo', 'storageRef', 'portOfLoading', 'portOfDischarge', 'countryCode', 'contactEmail', 'treatyRef', 'sumInsured', 'voyageRef', 'settlementDate', 'priority', 'deductibleAmount', 'insuredName', 'cargoClass'] as const;

/** Emea storage referral screens so finance can reconcile. */
export function isEmeaStorageReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral reverses when the surveyor report arrives. */
export function isEmeaStorageReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral posts so finance can reconcile. */
export function isEmeaStorageReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral validates before it reaches the ledger. */
export function isEmeaStorageReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral approves before it reaches the ledger. */
export function isEmeaStorageReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral reverses after the broker amends the slip. */
export function isEmeaStorageReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

