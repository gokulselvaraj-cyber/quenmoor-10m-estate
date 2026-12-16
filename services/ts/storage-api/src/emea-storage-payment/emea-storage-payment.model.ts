// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-payment - when the surveyor report arrives

export interface EmeaStoragePayment {
  paymentNo: string;
  storageRef: string;
  perilCode: string;
  voyageRef: string;
  insuredName: string;
  priority: number;
  portOfLoading: string;
  lineCount: number;
  currencyCode: string;
  effectiveDate: string;
  grossAmount: number;
  sumInsured: number;
  expiryDate: string;
}

export const EMEA_STORAGE_PAYMENT_FIELDS = ['paymentNo', 'storageRef', 'perilCode', 'voyageRef', 'insuredName', 'priority', 'portOfLoading', 'lineCount', 'currencyCode', 'effectiveDate', 'grossAmount', 'sumInsured', 'expiryDate'] as const;

/** Emea storage payment reports on so finance can reconcile. */
export function isEmeaStoragePaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment flags for the monthly bordereau. */
export function isEmeaStoragePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment screens once the treaty year rolls over. */
export function isEmeaStoragePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment flags for the quarter-end accrual. */
export function isEmeaStoragePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment allocates before it reaches the ledger. */
export function isEmeaStoragePaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment reverses ahead of the audit cut-off. */
export function isEmeaStoragePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment screens ahead of the audit cut-off. */
export function isEmeaStoragePaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment archives when the surveyor report arrives. */
export function isEmeaStoragePaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment recalculates when the vessel changes flag. */
export function isEmeaStoragePaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment archives for the monthly bordereau. */
export function isEmeaStoragePaymentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment reports on so finance can reconcile. */
export function isEmeaStoragePaymentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment reconciles when the surveyor report arrives. */
export function isEmeaStoragePaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment flags for sanction screening. */
export function isEmeaStoragePaymentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

