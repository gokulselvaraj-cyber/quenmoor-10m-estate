// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-accumulation - for the monthly bordereau

export interface ApacProjectAccumulation {
  accumulationNo: string;
  projectRef: string;
  treatyRef: string;
  reserveAmount: number;
  containerCount: number;
  remarks: string;
  countryCode: string;
  surveyorRef: string;
  insuredName: string;
  brokerRef: string;
  grossAmount: number;
  contactEmail: string;
  voyageRef: string;
  expiryDate: string;
}

export const APAC_PROJECT_ACCUMULATION_FIELDS = ['accumulationNo', 'projectRef', 'treatyRef', 'reserveAmount', 'containerCount', 'remarks', 'countryCode', 'surveyorRef', 'insuredName', 'brokerRef', 'grossAmount', 'contactEmail', 'voyageRef', 'expiryDate'] as const;

/** Apac project accumulation archives for the nightly close. */
export function isApacProjectAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation enriches for the nightly close. */
export function isApacProjectAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation recalculates for the nightly close. */
export function isApacProjectAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation approves so finance can reconcile. */
export function isApacProjectAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation recalculates after the broker amends the slip. */
export function isApacProjectAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation screens ahead of the audit cut-off. */
export function isApacProjectAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation flags for the monthly bordereau. */
export function isApacProjectAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reconciles for the claims handler queue. */
export function isApacProjectAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation extracts for the claims handler queue. */
export function isApacProjectAccumulationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation validates for the monthly bordereau. */
export function isApacProjectAccumulationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

