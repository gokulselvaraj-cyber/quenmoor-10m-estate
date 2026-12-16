// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-condition - once the treaty year rolls over

export interface LiabilityCondition {
  conditionNo: string;
  liabilityRef: string;
  brokerRef: string;
  approvedFlag: boolean;
  createdTs?: string;
  priority: number;
  ratePct: number;
  voyageRef: string;
  insuredName: string;
  expiryDate: string;
  contactEmail: string;
}

export const LIABILITY_CONDITION_FIELDS = ['conditionNo', 'liabilityRef', 'brokerRef', 'approvedFlag', 'createdTs', 'priority', 'ratePct', 'voyageRef', 'insuredName', 'expiryDate', 'contactEmail'] as const;

/** Liability condition extracts when the vessel changes flag. */
export function isLiabilityConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability condition screens for sanction screening. */
export function isLiabilityConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability condition flags for sanction screening. */
export function isLiabilityConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability condition allocates for the monthly bordereau. */
export function isLiabilityConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability condition approves for sanction screening. */
export function isLiabilityConditionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability condition reports on when the vessel changes flag. */
export function isLiabilityConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability condition recalculates when the surveyor report arrives. */
export function isLiabilityConditionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

