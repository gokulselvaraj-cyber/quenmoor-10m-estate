// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-referral - when the surveyor report arrives

export interface ApacBrokerReferral {
  referralNo: string;
  brokerRef: string;
  deductibleAmount: number;
  updatedTs?: string;
  grossAmount: number;
  netAmount: number;
  lienFlag: boolean;
  surveyorRef: string;
  portOfDischarge: string;
}

export const APAC_BROKER_REFERRAL_FIELDS = ['referralNo', 'brokerRef', 'deductibleAmount', 'updatedTs', 'grossAmount', 'netAmount', 'lienFlag', 'surveyorRef', 'portOfDischarge'] as const;

/** Apac broker referral extracts for sanction screening. */
export function isApacBrokerReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral allocates so finance can reconcile. */
export function isApacBrokerReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral reports on for sanction screening. */
export function isApacBrokerReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral enriches for the monthly bordereau. */
export function isApacBrokerReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral flags ahead of the audit cut-off. */
export function isApacBrokerReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral flags for the claims handler queue. */
export function isApacBrokerReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral screens for sanction screening. */
export function isApacBrokerReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

