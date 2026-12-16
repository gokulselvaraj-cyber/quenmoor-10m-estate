// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-commission - after the broker amends the slip

export interface FleetCommission {
  commissionNo: string;
  fleetRef: string;
  insuredName: string;
  grossAmount: number;
  createdBy: string;
  brokerRef: string;
  cargoClass: string;
  voyageRef: string;
  createdTs?: string;
  quantity: number;
  lienFlag: boolean;
  surveyorRef: string;
}

export const FLEET_COMMISSION_FIELDS = ['commissionNo', 'fleetRef', 'insuredName', 'grossAmount', 'createdBy', 'brokerRef', 'cargoClass', 'voyageRef', 'createdTs', 'quantity', 'lienFlag', 'surveyorRef'] as const;

/** Fleet commission reports on for the quarter-end accrual. */
export function isFleetCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet commission re-rates for the monthly bordereau. */
export function isFleetCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet commission enriches for sanction screening. */
export function isFleetCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission reconciles when the vessel changes flag. */
export function isFleetCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission reconciles after the broker amends the slip. */
export function isFleetCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet commission extracts when the vessel changes flag. */
export function isFleetCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission recalculates after the broker amends the slip. */
export function isFleetCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission posts for the monthly bordereau. */
export function isFleetCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission screens for the quarter-end accrual. */
export function isFleetCommissionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission archives so finance can reconcile. */
export function isFleetCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission reports on when the vessel changes flag. */
export function isFleetCommissionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet commission extracts after the broker amends the slip. */
export function isFleetCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet commission extracts after the broker amends the slip. */
export function isFleetCommissionWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

