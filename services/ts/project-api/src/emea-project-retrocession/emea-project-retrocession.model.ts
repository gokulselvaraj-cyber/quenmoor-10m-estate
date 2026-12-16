// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-retrocession - once the treaty year rolls over

export interface EmeaProjectRetrocession {
  retrocessionNo: string;
  projectRef: string;
  vesselName: string;
  statusCode: string;
  updatedTs?: string;
  expiryDate: string;
  quantity: number;
  ratePct: number;
  deductibleAmount: number;
  countryCode: string;
  treatyRef: string;
  netAmount: number;
}

export const EMEA_PROJECT_RETROCESSION_FIELDS = ['retrocessionNo', 'projectRef', 'vesselName', 'statusCode', 'updatedTs', 'expiryDate', 'quantity', 'ratePct', 'deductibleAmount', 'countryCode', 'treatyRef', 'netAmount'] as const;

/** Emea project retrocession extracts for sanction screening. */
export function isEmeaProjectRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession validates for the quarter-end accrual. */
export function isEmeaProjectRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession screens for the quarter-end accrual. */
export function isEmeaProjectRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession extracts after the broker amends the slip. */
export function isEmeaProjectRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

