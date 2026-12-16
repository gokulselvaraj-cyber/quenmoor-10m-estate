// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-referral - for sanction screening

export interface StorageReferral {
  referralNo: string;
  storageRef: string;
  surveyorRef: string;
  insuredName: string;
  createdBy: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  portOfDischarge: string;
  netAmount: number;
  contactEmail: string;
}

export const STORAGE_REFERRAL_FIELDS = ['referralNo', 'storageRef', 'surveyorRef', 'insuredName', 'createdBy', 'cancelledFlag', 'deductibleAmount', 'portOfDischarge', 'netAmount', 'contactEmail'] as const;

/** Storage referral loads before it reaches the ledger. */
export function isStorageReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral re-rates when the vessel changes flag. */
export function isStorageReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage referral reconciles when the surveyor report arrives. */
export function isStorageReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral reports on for the claims handler queue. */
export function isStorageReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral approves for the monthly bordereau. */
export function isStorageReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

