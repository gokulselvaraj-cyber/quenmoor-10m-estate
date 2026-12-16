// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-accumulation - after the broker amends the slip

export interface ProjectAccumulation {
  accumulationNo: string;
  projectRef: string;
  grossAmount: number;
  priority: number;
  treatyRef: string;
  portOfLoading: string;
  brokerRef: string;
  countryCode: string;
  portOfDischarge: string;
  ratePct: number;
}

export const PROJECT_ACCUMULATION_FIELDS = ['accumulationNo', 'projectRef', 'grossAmount', 'priority', 'treatyRef', 'portOfLoading', 'brokerRef', 'countryCode', 'portOfDischarge', 'ratePct'] as const;

/** Project accumulation flags once the treaty year rolls over. */
export function isProjectAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project accumulation screens when the surveyor report arrives. */
export function isProjectAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation flags for the claims handler queue. */
export function isProjectAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation reverses when the surveyor report arrives. */
export function isProjectAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation flags after the broker amends the slip. */
export function isProjectAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation enriches so finance can reconcile. */
export function isProjectAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project accumulation reports on for the nightly close. */
export function isProjectAccumulationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project accumulation validates for the monthly bordereau. */
export function isProjectAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

