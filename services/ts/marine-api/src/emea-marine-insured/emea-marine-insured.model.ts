// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-insured - for the claims handler queue

export interface EmeaMarineInsured {
  insuredNo: string;
  marineRef: string;
  portOfDischarge: string;
  createdTs?: string;
  createdBy: string;
  voyageRef: string;
  quantity: number;
  statusCode: string;
  priority: number;
  surveyorRef: string;
}

export const EMEA_MARINE_INSURED_FIELDS = ['insuredNo', 'marineRef', 'portOfDischarge', 'createdTs', 'createdBy', 'voyageRef', 'quantity', 'statusCode', 'priority', 'surveyorRef'] as const;

/** Emea marine insured reports on for the claims handler queue. */
export function isEmeaMarineInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine insured validates after the broker amends the slip. */
export function isEmeaMarineInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured reconciles ahead of the audit cut-off. */
export function isEmeaMarineInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine insured re-rates for the quarter-end accrual. */
export function isEmeaMarineInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine insured approves when the vessel changes flag. */
export function isEmeaMarineInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine insured approves for the nightly close. */
export function isEmeaMarineInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine insured re-rates when the vessel changes flag. */
export function isEmeaMarineInsuredWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

