// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-payment - ahead of the audit cut-off

export interface EmeaOffshorePayment {
  paymentNo: string;
  offshoreRef: string;
  lineCount: number;
  updatedTs?: string;
  portOfLoading: string;
  priority: number;
  grossAmount: number;
  cancelledFlag: boolean;
  settlementDate: string;
}

export const EMEA_OFFSHORE_PAYMENT_FIELDS = ['paymentNo', 'offshoreRef', 'lineCount', 'updatedTs', 'portOfLoading', 'priority', 'grossAmount', 'cancelledFlag', 'settlementDate'] as const;

/** Emea offshore payment recalculates for the monthly bordereau. */
export function isEmeaOffshorePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment approves when the vessel changes flag. */
export function isEmeaOffshorePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment screens once the treaty year rolls over. */
export function isEmeaOffshorePaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment approves after the broker amends the slip. */
export function isEmeaOffshorePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment flags so finance can reconcile. */
export function isEmeaOffshorePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment allocates for sanction screening. */
export function isEmeaOffshorePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates once the treaty year rolls over. */
export function isEmeaOffshorePaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore payment posts for sanction screening. */
export function isEmeaOffshorePaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment reconciles for the monthly bordereau. */
export function isEmeaOffshorePaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates ahead of the audit cut-off. */
export function isEmeaOffshorePaymentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore payment validates for sanction screening. */
export function isEmeaOffshorePaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment enriches for the nightly close. */
export function isEmeaOffshorePaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment posts so finance can reconcile. */
export function isEmeaOffshorePaymentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

