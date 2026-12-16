// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-referral - for the claims handler queue

export interface ProjectReferral {
  referralNo: string;
  projectRef: string;
  surveyorRef: string;
  treatyRef: string;
  portOfLoading: string;
  createdBy: string;
  lienFlag: boolean;
  brokerRef: string;
  createdTs?: string;
}

export const PROJECT_REFERRAL_FIELDS = ['referralNo', 'projectRef', 'surveyorRef', 'treatyRef', 'portOfLoading', 'createdBy', 'lienFlag', 'brokerRef', 'createdTs'] as const;

/** Project referral allocates after the broker amends the slip. */
export function isProjectReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project referral approves when the vessel changes flag. */
export function isProjectReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project referral re-rates when the vessel changes flag. */
export function isProjectReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project referral extracts when the surveyor report arrives. */
export function isProjectReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project referral approves for the claims handler queue. */
export function isProjectReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project referral screens for the monthly bordereau. */
export function isProjectReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

