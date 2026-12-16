// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-referral - once the treaty year rolls over

export interface CargoReferral {
  referralNo: string;
  cargoRef: string;
  priority: number;
  remarks: string;
  updatedTs?: string;
  insuredName: string;
  approvedFlag: boolean;
  lienFlag: boolean;
  statusCode: string;
  sumInsured: number;
  brokerRef: string;
  ratePct: number;
}

export const CARGO_REFERRAL_FIELDS = ['referralNo', 'cargoRef', 'priority', 'remarks', 'updatedTs', 'insuredName', 'approvedFlag', 'lienFlag', 'statusCode', 'sumInsured', 'brokerRef', 'ratePct'] as const;

/** Cargo referral re-rates for the nightly close. */
export function isCargoReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral extracts so finance can reconcile. */
export function isCargoReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral archives once the treaty year rolls over. */
export function isCargoReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral approves once the treaty year rolls over. */
export function isCargoReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral re-rates so finance can reconcile. */
export function isCargoReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral loads for the claims handler queue. */
export function isCargoReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral archives for the claims handler queue. */
export function isCargoReferralWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral re-rates for the claims handler queue. */
export function isCargoReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral reports on for sanction screening. */
export function isCargoReferralWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral posts after the broker amends the slip. */
export function isCargoReferralWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral reconciles for the monthly bordereau. */
export function isCargoReferralWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral recalculates for the nightly close. */
export function isCargoReferralWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral extracts when the surveyor report arrives. */
export function isCargoReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

