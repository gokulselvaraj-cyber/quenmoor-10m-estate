// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-retrocession - when the vessel changes flag

export interface ReinsuranceRetrocession {
  retrocessionNo: string;
  reinsuranceRef: string;
  insuredName: string;
  netAmount: number;
  treatyRef: string;
  brokerRef: string;
  lienFlag: boolean;
  countryCode: string;
  updatedTs?: string;
  expiryDate: string;
  quantity: number;
  sumInsured: number;
  voyageRef: string;
}

export const REINSURANCE_RETROCESSION_FIELDS = ['retrocessionNo', 'reinsuranceRef', 'insuredName', 'netAmount', 'treatyRef', 'brokerRef', 'lienFlag', 'countryCode', 'updatedTs', 'expiryDate', 'quantity', 'sumInsured', 'voyageRef'] as const;

/** Reinsurance retrocession reconciles for the quarter-end accrual. */
export function isReinsuranceRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession approves once the treaty year rolls over. */
export function isReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession posts before it reaches the ledger. */
export function isReinsuranceRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession flags after the broker amends the slip. */
export function isReinsuranceRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession screens for sanction screening. */
export function isReinsuranceRetrocessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession flags before it reaches the ledger. */
export function isReinsuranceRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession reports on once the treaty year rolls over. */
export function isReinsuranceRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

