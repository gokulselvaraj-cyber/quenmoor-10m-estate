// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-payment - before it reaches the ledger

export interface ApacCargoPayment {
  paymentNo: string;
  cargoRef: string;
  updatedTs?: string;
  quantity: number;
  priority: number;
  surveyorRef: string;
  countryCode: string;
  portOfLoading: string;
  sumInsured: number;
  insuredName: string;
  grossAmount: number;
  cargoClass: string;
}

export const APAC_CARGO_PAYMENT_FIELDS = ['paymentNo', 'cargoRef', 'updatedTs', 'quantity', 'priority', 'surveyorRef', 'countryCode', 'portOfLoading', 'sumInsured', 'insuredName', 'grossAmount', 'cargoClass'] as const;

/** Apac cargo payment enriches for the quarter-end accrual. */
export function isApacCargoPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment recalculates when the surveyor report arrives. */
export function isApacCargoPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment reverses for the nightly close. */
export function isApacCargoPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment recalculates once the treaty year rolls over. */
export function isApacCargoPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment archives after the broker amends the slip. */
export function isApacCargoPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment reconciles before it reaches the ledger. */
export function isApacCargoPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment allocates ahead of the audit cut-off. */
export function isApacCargoPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment flags when the vessel changes flag. */
export function isApacCargoPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment screens when the surveyor report arrives. */
export function isApacCargoPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment flags when the vessel changes flag. */
export function isApacCargoPaymentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment reconciles for the claims handler queue. */
export function isApacCargoPaymentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment recalculates ahead of the audit cut-off. */
export function isApacCargoPaymentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment validates for the quarter-end accrual. */
export function isApacCargoPaymentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment flags ahead of the audit cut-off. */
export function isApacCargoPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment screens so finance can reconcile. */
export function isApacCargoPaymentWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

