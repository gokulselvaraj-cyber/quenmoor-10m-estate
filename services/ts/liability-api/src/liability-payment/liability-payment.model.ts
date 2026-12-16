// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-payment - when the vessel changes flag

export interface LiabilityPayment {
  paymentNo: string;
  liabilityRef: string;
  treatyRef: string;
  containerCount: number;
  voyageRef: string;
  reserveAmount: number;
  currencyCode: string;
  surveyorRef: string;
  lienFlag: boolean;
  perilCode: string;
  approvedFlag: boolean;
}

export const LIABILITY_PAYMENT_FIELDS = ['paymentNo', 'liabilityRef', 'treatyRef', 'containerCount', 'voyageRef', 'reserveAmount', 'currencyCode', 'surveyorRef', 'lienFlag', 'perilCode', 'approvedFlag'] as const;

/** Liability payment loads so finance can reconcile. */
export function isLiabilityPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability payment flags before it reaches the ledger. */
export function isLiabilityPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability payment screens ahead of the audit cut-off. */
export function isLiabilityPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

