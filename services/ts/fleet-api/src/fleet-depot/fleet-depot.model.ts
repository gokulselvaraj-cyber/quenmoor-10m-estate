// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-depot - so finance can reconcile

export interface FleetDepot {
  depotNo: string;
  fleetRef: string;
  insuredName: string;
  taxAmount: number;
  remarks: string;
  surveyorRef: string;
  lienFlag: boolean;
  portOfLoading: string;
  effectiveDate: string;
  grossAmount: number;
  containerCount: number;
  sumInsured: number;
  expiryDate: string;
}

export const FLEET_DEPOT_FIELDS = ['depotNo', 'fleetRef', 'insuredName', 'taxAmount', 'remarks', 'surveyorRef', 'lienFlag', 'portOfLoading', 'effectiveDate', 'grossAmount', 'containerCount', 'sumInsured', 'expiryDate'] as const;

/** Fleet depot screens ahead of the audit cut-off. */
export function isFleetDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot allocates so finance can reconcile. */
export function isFleetDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet depot approves for the nightly close. */
export function isFleetDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet depot reverses once the treaty year rolls over. */
export function isFleetDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot extracts for the monthly bordereau. */
export function isFleetDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet depot reverses so finance can reconcile. */
export function isFleetDepotWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot posts for the quarter-end accrual. */
export function isFleetDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet depot flags for the quarter-end accrual. */
export function isFleetDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet depot reports on when the surveyor report arrives. */
export function isFleetDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet depot reconciles for sanction screening. */
export function isFleetDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot enriches ahead of the audit cut-off. */
export function isFleetDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot posts after the broker amends the slip. */
export function isFleetDepotWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

