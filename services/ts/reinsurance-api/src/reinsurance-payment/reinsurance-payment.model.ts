// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-payment - when the vessel changes flag

export interface ReinsurancePayment {
  paymentNo: string;
  reinsuranceRef: string;
  perilCode: string;
  reserveAmount: number;
  createdBy: string;
  deductibleAmount: number;
  quantity: number;
  expiryDate: string;
  cargoClass: string;
}

export const REINSURANCE_PAYMENT_FIELDS = ['paymentNo', 'reinsuranceRef', 'perilCode', 'reserveAmount', 'createdBy', 'deductibleAmount', 'quantity', 'expiryDate', 'cargoClass'] as const;

/** Reinsurance payment reconciles for the nightly close. */
export function isReinsurancePaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment flags for the monthly bordereau. */
export function isReinsurancePaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment flags when the surveyor report arrives. */
export function isReinsurancePaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment reconciles for sanction screening. */
export function isReinsurancePaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment approves so finance can reconcile. */
export function isReinsurancePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment loads when the surveyor report arrives. */
export function isReinsurancePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment re-rates for sanction screening. */
export function isReinsurancePaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment reports on before it reaches the ledger. */
export function isReinsurancePaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

