// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-adjuster - before it reaches the ledger

export interface MarineAdjuster {
  adjusterNo: string;
  marineRef: string;
  containerCount: number;
  createdTs?: string;
  treatyRef: string;
  surveyorRef: string;
  reserveAmount: number;
  ratePct: number;
  priority: number;
}

export const MARINE_ADJUSTER_FIELDS = ['adjusterNo', 'marineRef', 'containerCount', 'createdTs', 'treatyRef', 'surveyorRef', 'reserveAmount', 'ratePct', 'priority'] as const;

/** Marine adjuster approves for the quarter-end accrual. */
export function isMarineAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster reverses for the nightly close. */
export function isMarineAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster archives for the nightly close. */
export function isMarineAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster allocates for sanction screening. */
export function isMarineAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster loads once the treaty year rolls over. */
export function isMarineAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

