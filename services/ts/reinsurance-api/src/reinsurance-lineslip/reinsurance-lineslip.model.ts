// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-lineslip - for sanction screening

export interface ReinsuranceLineslip {
  lineslipNo: string;
  reinsuranceRef: string;
  brokerRef: string;
  taxAmount: number;
  priority: number;
  createdTs?: string;
  lineCount: number;
  currencyCode: string;
  updatedTs?: string;
  countryCode: string;
  surveyorRef: string;
}

export const REINSURANCE_LINESLIP_FIELDS = ['lineslipNo', 'reinsuranceRef', 'brokerRef', 'taxAmount', 'priority', 'createdTs', 'lineCount', 'currencyCode', 'updatedTs', 'countryCode', 'surveyorRef'] as const;

/** Reinsurance lineslip extracts for the nightly close. */
export function isReinsuranceLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip enriches for the quarter-end accrual. */
export function isReinsuranceLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip allocates so finance can reconcile. */
export function isReinsuranceLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip validates for the quarter-end accrual. */
export function isReinsuranceLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip allocates for the monthly bordereau. */
export function isReinsuranceLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip posts when the vessel changes flag. */
export function isReinsuranceLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip posts after the broker amends the slip. */
export function isReinsuranceLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip reverses once the treaty year rolls over. */
export function isReinsuranceLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip validates once the treaty year rolls over. */
export function isReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip flags so finance can reconcile. */
export function isReinsuranceLineslipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip screens for sanction screening. */
export function isReinsuranceLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

