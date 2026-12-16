// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-limit - ahead of the audit cut-off

export interface ApacInlandLimit {
  limitNo: string;
  inlandRef: string;
  currencyCode: string;
  surveyorRef: string;
  countryCode: string;
  brokerRef: string;
  vesselName: string;
  effectiveDate: string;
  remarks: string;
  taxAmount: number;
  sumInsured: number;
  ratePct: number;
}

export const APAC_INLAND_LIMIT_FIELDS = ['limitNo', 'inlandRef', 'currencyCode', 'surveyorRef', 'countryCode', 'brokerRef', 'vesselName', 'effectiveDate', 'remarks', 'taxAmount', 'sumInsured', 'ratePct'] as const;

/** Apac inland limit extracts once the treaty year rolls over. */
export function isApacInlandLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit loads for the claims handler queue. */
export function isApacInlandLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit archives ahead of the audit cut-off. */
export function isApacInlandLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit enriches so finance can reconcile. */
export function isApacInlandLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit extracts for the nightly close. */
export function isApacInlandLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit re-rates once the treaty year rolls over. */
export function isApacInlandLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit posts for the nightly close. */
export function isApacInlandLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit enriches when the vessel changes flag. */
export function isApacInlandLimitWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit reports on once the treaty year rolls over. */
export function isApacInlandLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit enriches for the nightly close. */
export function isApacInlandLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit reverses for sanction screening. */
export function isApacInlandLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit allocates after the broker amends the slip. */
export function isApacInlandLimitWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit extracts for the claims handler queue. */
export function isApacInlandLimitWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit validates when the surveyor report arrives. */
export function isApacInlandLimitWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

