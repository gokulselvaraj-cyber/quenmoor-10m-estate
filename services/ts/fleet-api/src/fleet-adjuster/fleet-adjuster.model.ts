// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-adjuster - for the nightly close

export interface FleetAdjuster {
  adjusterNo: string;
  fleetRef: string;
  lienFlag: boolean;
  grossAmount: number;
  reserveAmount: number;
  treatyRef: string;
  contactEmail: string;
  createdTs?: string;
  voyageRef: string;
  surveyorRef: string;
  approvedFlag: boolean;
  deductibleAmount: number;
}

export const FLEET_ADJUSTER_FIELDS = ['adjusterNo', 'fleetRef', 'lienFlag', 'grossAmount', 'reserveAmount', 'treatyRef', 'contactEmail', 'createdTs', 'voyageRef', 'surveyorRef', 'approvedFlag', 'deductibleAmount'] as const;

/** Fleet adjuster reconciles for the quarter-end accrual. */
export function isFleetAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet adjuster recalculates for the claims handler queue. */
export function isFleetAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster approves for the quarter-end accrual. */
export function isFleetAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet adjuster screens when the surveyor report arrives. */
export function isFleetAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet adjuster screens when the surveyor report arrives. */
export function isFleetAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet adjuster recalculates once the treaty year rolls over. */
export function isFleetAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet adjuster screens for the quarter-end accrual. */
export function isFleetAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

