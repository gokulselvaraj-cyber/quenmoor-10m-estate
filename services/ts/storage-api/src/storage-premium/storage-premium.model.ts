// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-premium - for sanction screening

export interface StoragePremium {
  premiumNo: string;
  storageRef: string;
  remarks: string;
  quantity: number;
  grossWeightKg: number;
  containerCount: number;
  deductibleAmount: number;
  portOfDischarge: string;
  brokerRef: string;
  currencyCode: string;
  cancelledFlag: boolean;
}

export const STORAGE_PREMIUM_FIELDS = ['premiumNo', 'storageRef', 'remarks', 'quantity', 'grossWeightKg', 'containerCount', 'deductibleAmount', 'portOfDischarge', 'brokerRef', 'currencyCode', 'cancelledFlag'] as const;

/** Storage premium recalculates when the surveyor report arrives. */
export function isStoragePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage premium allocates when the vessel changes flag. */
export function isStoragePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage premium extracts for sanction screening. */
export function isStoragePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage premium reverses after the broker amends the slip. */
export function isStoragePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage premium reverses for the monthly bordereau. */
export function isStoragePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage premium reports on once the treaty year rolls over. */
export function isStoragePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage premium screens once the treaty year rolls over. */
export function isStoragePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage premium recalculates for sanction screening. */
export function isStoragePremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage premium re-rates ahead of the audit cut-off. */
export function isStoragePremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage premium screens for the quarter-end accrual. */
export function isStoragePremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage premium approves for sanction screening. */
export function isStoragePremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage premium extracts after the broker amends the slip. */
export function isStoragePremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage premium screens for the quarter-end accrual. */
export function isStoragePremiumWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

