// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-payment - for the claims handler queue

export interface ApacOffshorePayment {
  paymentNo: string;
  offshoreRef: string;
  netAmount: number;
  grossWeightKg: number;
  containerCount: number;
  brokerRef: string;
  currencyCode: string;
  approvedFlag: boolean;
  lineCount: number;
  lienFlag: boolean;
  statusCode: string;
  vesselName: string;
}

export const APAC_OFFSHORE_PAYMENT_FIELDS = ['paymentNo', 'offshoreRef', 'netAmount', 'grossWeightKg', 'containerCount', 'brokerRef', 'currencyCode', 'approvedFlag', 'lineCount', 'lienFlag', 'statusCode', 'vesselName'] as const;

/** Apac offshore payment reconciles before it reaches the ledger. */
export function isApacOffshorePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment screens for the claims handler queue. */
export function isApacOffshorePaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment recalculates once the treaty year rolls over. */
export function isApacOffshorePaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment enriches when the surveyor report arrives. */
export function isApacOffshorePaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reports on so finance can reconcile. */
export function isApacOffshorePaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment archives after the broker amends the slip. */
export function isApacOffshorePaymentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment posts when the surveyor report arrives. */
export function isApacOffshorePaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment posts for the claims handler queue. */
export function isApacOffshorePaymentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment approves for the quarter-end accrual. */
export function isApacOffshorePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment enriches after the broker amends the slip. */
export function isApacOffshorePaymentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment allocates so finance can reconcile. */
export function isApacOffshorePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reports on ahead of the audit cut-off. */
export function isApacOffshorePaymentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

