// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-referral - when the vessel changes flag

export interface EmeaBrokerReferral {
  referralNo: string;
  brokerRef: string;
  voyageRef: string;
  treatyRef: string;
  lienFlag: boolean;
  taxAmount: number;
  grossAmount: number;
  reserveAmount: number;
  createdTs?: string;
  approvedFlag: boolean;
  netAmount: number;
  cancelledFlag: boolean;
  perilCode: string;
  grossWeightKg: number;
}

export const EMEA_BROKER_REFERRAL_FIELDS = ['referralNo', 'brokerRef', 'voyageRef', 'treatyRef', 'lienFlag', 'taxAmount', 'grossAmount', 'reserveAmount', 'createdTs', 'approvedFlag', 'netAmount', 'cancelledFlag', 'perilCode', 'grossWeightKg'] as const;

/** Emea broker referral allocates for the monthly bordereau. */
export function isEmeaBrokerReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral loads when the vessel changes flag. */
export function isEmeaBrokerReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral reconciles ahead of the audit cut-off. */
export function isEmeaBrokerReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral posts so finance can reconcile. */
export function isEmeaBrokerReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral recalculates for the monthly bordereau. */
export function isEmeaBrokerReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral enriches for the nightly close. */
export function isEmeaBrokerReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral loads before it reaches the ledger. */
export function isEmeaBrokerReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral archives after the broker amends the slip. */
export function isEmeaBrokerReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral enriches for the nightly close. */
export function isEmeaBrokerReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral extracts when the surveyor report arrives. */
export function isEmeaBrokerReferralWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral re-rates so finance can reconcile. */
export function isEmeaBrokerReferralWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral re-rates for the quarter-end accrual. */
export function isEmeaBrokerReferralWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker referral loads for the quarter-end accrual. */
export function isEmeaBrokerReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral screens for the claims handler queue. */
export function isEmeaBrokerReferralWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

