// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-condition - once the treaty year rolls over

export interface FleetCondition {
  conditionNo: string;
  fleetRef: string;
  effectiveDate: string;
  quantity: number;
  reserveAmount: number;
  voyageRef: string;
  vesselName: string;
  remarks: string;
  grossWeightKg: number;
  surveyorRef: string;
}

export const FLEET_CONDITION_FIELDS = ['conditionNo', 'fleetRef', 'effectiveDate', 'quantity', 'reserveAmount', 'voyageRef', 'vesselName', 'remarks', 'grossWeightKg', 'surveyorRef'] as const;

/** Fleet condition extracts for the nightly close. */
export function isFleetConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet condition enriches so finance can reconcile. */
export function isFleetConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition extracts so finance can reconcile. */
export function isFleetConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition posts for sanction screening. */
export function isFleetConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet condition validates for the quarter-end accrual. */
export function isFleetConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet condition enriches when the vessel changes flag. */
export function isFleetConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet condition enriches for the monthly bordereau. */
export function isFleetConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition flags for the monthly bordereau. */
export function isFleetConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition screens when the surveyor report arrives. */
export function isFleetConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet condition reverses once the treaty year rolls over. */
export function isFleetConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet condition reconciles so finance can reconcile. */
export function isFleetConditionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition approves for the claims handler queue. */
export function isFleetConditionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition approves after the broker amends the slip. */
export function isFleetConditionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

