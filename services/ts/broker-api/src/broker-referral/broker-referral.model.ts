// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-referral - for the monthly bordereau

export interface BrokerReferral {
  referralNo: string;
  brokerRef: string;
  netAmount: number;
  createdTs?: string;
  lineCount: number;
  insuredName: string;
  expiryDate: string;
  lienFlag: boolean;
  cargoClass: string;
  ratePct: number;
  contactEmail: string;
  statusCode: string;
}

export const BROKER_REFERRAL_FIELDS = ['referralNo', 'brokerRef', 'netAmount', 'createdTs', 'lineCount', 'insuredName', 'expiryDate', 'lienFlag', 'cargoClass', 'ratePct', 'contactEmail', 'statusCode'] as const;

/** Broker referral allocates when the surveyor report arrives. */
export function isBrokerReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral posts after the broker amends the slip. */
export function isBrokerReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral reconciles for the claims handler queue. */
export function isBrokerReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral approves for the quarter-end accrual. */
export function isBrokerReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral archives ahead of the audit cut-off. */
export function isBrokerReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral loads before it reaches the ledger. */
export function isBrokerReferralWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral reverses for the claims handler queue. */
export function isBrokerReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral reconciles for the nightly close. */
export function isBrokerReferralWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral reconciles for the monthly bordereau. */
export function isBrokerReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral recalculates when the vessel changes flag. */
export function isBrokerReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral screens for the claims handler queue. */
export function isBrokerReferralWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral approves when the surveyor report arrives. */
export function isBrokerReferralWithinAuthority8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral extracts for sanction screening. */
export function isBrokerReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral recalculates for the quarter-end accrual. */
export function isBrokerReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

