// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-rate - ahead of the audit cut-off

export interface ApacProjectRate {
  rateNo: string;
  projectRef: string;
  portOfDischarge: string;
  settlementDate: string;
  updatedTs?: string;
  deductibleAmount: number;
  contactEmail: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
  netAmount: number;
  statusCode: string;
  containerCount: number;
}

export const APAC_PROJECT_RATE_FIELDS = ['rateNo', 'projectRef', 'portOfDischarge', 'settlementDate', 'updatedTs', 'deductibleAmount', 'contactEmail', 'lienFlag', 'cancelledFlag', 'netAmount', 'statusCode', 'containerCount'] as const;

/** Apac project rate approves for the monthly bordereau. */
export function isApacProjectRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate archives for the nightly close. */
export function isApacProjectRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project rate allocates for the monthly bordereau. */
export function isApacProjectRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate allocates for the nightly close. */
export function isApacProjectRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate approves when the surveyor report arrives. */
export function isApacProjectRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project rate reconciles when the vessel changes flag. */
export function isApacProjectRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate screens for the nightly close. */
export function isApacProjectRateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project rate screens before it reaches the ledger. */
export function isApacProjectRateWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate posts before it reaches the ledger. */
export function isApacProjectRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

