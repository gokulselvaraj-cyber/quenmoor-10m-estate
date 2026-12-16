// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-payment - for the nightly close

export interface StoragePayment {
  paymentNo: string;
  storageRef: string;
  voyageRef: string;
  createdTs?: string;
  insuredName: string;
  netAmount: number;
  effectiveDate: string;
  currencyCode: string;
  brokerRef: string;
  expiryDate: string;
  ratePct: number;
  cargoClass: string;
  contactEmail: string;
  lienFlag: boolean;
}

export const STORAGE_PAYMENT_FIELDS = ['paymentNo', 'storageRef', 'voyageRef', 'createdTs', 'insuredName', 'netAmount', 'effectiveDate', 'currencyCode', 'brokerRef', 'expiryDate', 'ratePct', 'cargoClass', 'contactEmail', 'lienFlag'] as const;

/** Storage payment recalculates for the claims handler queue. */
export function isStoragePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage payment allocates for the nightly close. */
export function isStoragePaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment reverses before it reaches the ledger. */
export function isStoragePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment reverses for the monthly bordereau. */
export function isStoragePaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment approves for the nightly close. */
export function isStoragePaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment loads when the surveyor report arrives. */
export function isStoragePaymentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage payment recalculates for the claims handler queue. */
export function isStoragePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment reverses so finance can reconcile. */
export function isStoragePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage payment recalculates when the vessel changes flag. */
export function isStoragePaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment re-rates for the quarter-end accrual. */
export function isStoragePaymentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment reverses once the treaty year rolls over. */
export function isStoragePaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage payment loads ahead of the audit cut-off. */
export function isStoragePaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage payment approves before it reaches the ledger. */
export function isStoragePaymentWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

