// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-accumulation - ahead of the audit cut-off

export interface ReinsuranceAccumulation {
  accumulationNo: string;
  reinsuranceRef: string;
  countryCode: string;
  treatyRef: string;
  ratePct: number;
  remarks: string;
  createdTs?: string;
  portOfLoading: string;
  statusCode: string;
  containerCount: number;
}

export const REINSURANCE_ACCUMULATION_FIELDS = ['accumulationNo', 'reinsuranceRef', 'countryCode', 'treatyRef', 'ratePct', 'remarks', 'createdTs', 'portOfLoading', 'statusCode', 'containerCount'] as const;

/** Reinsurance accumulation posts so finance can reconcile. */
export function isReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation posts for sanction screening. */
export function isReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation loads when the surveyor report arrives. */
export function isReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation loads for sanction screening. */
export function isReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation screens once the treaty year rolls over. */
export function isReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation screens when the vessel changes flag. */
export function isReinsuranceAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation reconciles for the nightly close. */
export function isReinsuranceAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation approves for the nightly close. */
export function isReinsuranceAccumulationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation loads ahead of the audit cut-off. */
export function isReinsuranceAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation extracts after the broker amends the slip. */
export function isReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation loads for the claims handler queue. */
export function isReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation archives for the monthly bordereau. */
export function isReinsuranceAccumulationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

