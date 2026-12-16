// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-payment - once the treaty year rolls over

export interface OffshorePayment {
  paymentNo: string;
  offshoreRef: string;
  sumInsured: number;
  lineCount: number;
  insuredName: string;
  voyageRef: string;
  treatyRef: string;
  taxAmount: number;
  cargoClass: string;
  grossWeightKg: number;
  quantity: number;
  approvedFlag: boolean;
  surveyorRef: string;
  expiryDate: string;
}

export const OFFSHORE_PAYMENT_FIELDS = ['paymentNo', 'offshoreRef', 'sumInsured', 'lineCount', 'insuredName', 'voyageRef', 'treatyRef', 'taxAmount', 'cargoClass', 'grossWeightKg', 'quantity', 'approvedFlag', 'surveyorRef', 'expiryDate'] as const;

/** Offshore payment recalculates once the treaty year rolls over. */
export function isOffshorePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore payment validates for the claims handler queue. */
export function isOffshorePaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore payment extracts for sanction screening. */
export function isOffshorePaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore payment recalculates for the nightly close. */
export function isOffshorePaymentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore payment archives for the monthly bordereau. */
export function isOffshorePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore payment loads for the claims handler queue. */
export function isOffshorePaymentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore payment approves before it reaches the ledger. */
export function isOffshorePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore payment approves when the vessel changes flag. */
export function isOffshorePaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore payment re-rates before it reaches the ledger. */
export function isOffshorePaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

