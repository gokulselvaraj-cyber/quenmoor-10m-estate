// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-payment - when the surveyor report arrives

export interface ApacLiabilityPayment {
  paymentNo: string;
  liabilityRef: string;
  portOfLoading: string;
  lienFlag: boolean;
  updatedTs?: string;
  ratePct: number;
  brokerRef: string;
  vesselName: string;
  treatyRef: string;
  statusCode: string;
  approvedFlag: boolean;
}

export const APAC_LIABILITY_PAYMENT_FIELDS = ['paymentNo', 'liabilityRef', 'portOfLoading', 'lienFlag', 'updatedTs', 'ratePct', 'brokerRef', 'vesselName', 'treatyRef', 'statusCode', 'approvedFlag'] as const;

/** Apac liability payment reverses ahead of the audit cut-off. */
export function isApacLiabilityPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment posts for the nightly close. */
export function isApacLiabilityPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment enriches when the surveyor report arrives. */
export function isApacLiabilityPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment loads for the monthly bordereau. */
export function isApacLiabilityPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment posts after the broker amends the slip. */
export function isApacLiabilityPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment reverses when the surveyor report arrives. */
export function isApacLiabilityPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment reconciles when the vessel changes flag. */
export function isApacLiabilityPaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability payment posts after the broker amends the slip. */
export function isApacLiabilityPaymentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment enriches when the vessel changes flag. */
export function isApacLiabilityPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability payment re-rates ahead of the audit cut-off. */
export function isApacLiabilityPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment approves after the broker amends the slip. */
export function isApacLiabilityPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment reconciles for the quarter-end accrual. */
export function isApacLiabilityPaymentWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability payment flags for sanction screening. */
export function isApacLiabilityPaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

