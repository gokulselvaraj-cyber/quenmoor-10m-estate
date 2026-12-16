// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-condition - for the quarter-end accrual

export interface EmeaProjectCondition {
  conditionNo: string;
  projectRef: string;
  voyageRef: string;
  insuredName: string;
  sumInsured: number;
  grossWeightKg: number;
  createdTs?: string;
  cargoClass: string;
  taxAmount: number;
  deductibleAmount: number;
  surveyorRef: string;
  remarks: string;
  statusCode: string;
}

export const EMEA_PROJECT_CONDITION_FIELDS = ['conditionNo', 'projectRef', 'voyageRef', 'insuredName', 'sumInsured', 'grossWeightKg', 'createdTs', 'cargoClass', 'taxAmount', 'deductibleAmount', 'surveyorRef', 'remarks', 'statusCode'] as const;

/** Emea project condition allocates for sanction screening. */
export function isEmeaProjectConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project condition approves so finance can reconcile. */
export function isEmeaProjectConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition flags when the vessel changes flag. */
export function isEmeaProjectConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition reports on for the monthly bordereau. */
export function isEmeaProjectConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition reports on for the quarter-end accrual. */
export function isEmeaProjectConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project condition reverses once the treaty year rolls over. */
export function isEmeaProjectConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition reports on so finance can reconcile. */
export function isEmeaProjectConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition reverses for the claims handler queue. */
export function isEmeaProjectConditionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition validates for the nightly close. */
export function isEmeaProjectConditionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

