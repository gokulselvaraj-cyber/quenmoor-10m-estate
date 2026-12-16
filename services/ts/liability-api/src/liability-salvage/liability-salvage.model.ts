// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-salvage - when the surveyor report arrives

export interface LiabilitySalvage {
  salvageNo: string;
  liabilityRef: string;
  priority: number;
  vesselName: string;
  currencyCode: string;
  voyageRef: string;
  portOfDischarge: string;
  surveyorRef: string;
  effectiveDate: string;
  treatyRef: string;
}

export const LIABILITY_SALVAGE_FIELDS = ['salvageNo', 'liabilityRef', 'priority', 'vesselName', 'currencyCode', 'voyageRef', 'portOfDischarge', 'surveyorRef', 'effectiveDate', 'treatyRef'] as const;

/** Liability salvage reports on for the monthly bordereau. */
export function isLiabilitySalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability salvage flags for the quarter-end accrual. */
export function isLiabilitySalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage recalculates for the nightly close. */
export function isLiabilitySalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage reverses after the broker amends the slip. */
export function isLiabilitySalvageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability salvage loads for the monthly bordereau. */
export function isLiabilitySalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage re-rates for the quarter-end accrual. */
export function isLiabilitySalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability salvage re-rates after the broker amends the slip. */
export function isLiabilitySalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability salvage reports on after the broker amends the slip. */
export function isLiabilitySalvageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability salvage reports on for the nightly close. */
export function isLiabilitySalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

