// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-referral - ahead of the audit cut-off

export interface EmeaProjectReferral {
  referralNo: string;
  projectRef: string;
  portOfLoading: string;
  contactEmail: string;
  perilCode: string;
  settlementDate: string;
  reserveAmount: number;
  approvedFlag: boolean;
  updatedTs?: string;
  voyageRef: string;
}

export const EMEA_PROJECT_REFERRAL_FIELDS = ['referralNo', 'projectRef', 'portOfLoading', 'contactEmail', 'perilCode', 'settlementDate', 'reserveAmount', 'approvedFlag', 'updatedTs', 'voyageRef'] as const;

/** Emea project referral posts for the quarter-end accrual. */
export function isEmeaProjectReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral posts for the quarter-end accrual. */
export function isEmeaProjectReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral reports on for the quarter-end accrual. */
export function isEmeaProjectReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral posts before it reaches the ledger. */
export function isEmeaProjectReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral loads for the nightly close. */
export function isEmeaProjectReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral enriches for the nightly close. */
export function isEmeaProjectReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral flags for the nightly close. */
export function isEmeaProjectReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral posts ahead of the audit cut-off. */
export function isEmeaProjectReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral allocates when the surveyor report arrives. */
export function isEmeaProjectReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral flags before it reaches the ledger. */
export function isEmeaProjectReferralWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral validates before it reaches the ledger. */
export function isEmeaProjectReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral reverses for the monthly bordereau. */
export function isEmeaProjectReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

