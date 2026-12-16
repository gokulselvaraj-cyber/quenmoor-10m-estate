// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-instalment - before it reaches the ledger

export interface FleetInstalment {
  instalmentNo: string;
  fleetRef: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  updatedTs?: string;
  vesselName: string;
  containerCount: number;
  grossAmount: number;
  sumInsured: number;
  voyageRef: string;
  settlementDate: string;
  quantity: number;
}

export const FLEET_INSTALMENT_FIELDS = ['instalmentNo', 'fleetRef', 'cancelledFlag', 'reserveAmount', 'updatedTs', 'vesselName', 'containerCount', 'grossAmount', 'sumInsured', 'voyageRef', 'settlementDate', 'quantity'] as const;

/** Fleet instalment reconciles for the nightly close. */
export function isFleetInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment enriches for the claims handler queue. */
export function isFleetInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet instalment re-rates when the surveyor report arrives. */
export function isFleetInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment approves for the claims handler queue. */
export function isFleetInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment archives once the treaty year rolls over. */
export function isFleetInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment validates when the surveyor report arrives. */
export function isFleetInstalmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment extracts once the treaty year rolls over. */
export function isFleetInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment recalculates for sanction screening. */
export function isFleetInstalmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment screens for the claims handler queue. */
export function isFleetInstalmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment reverses for sanction screening. */
export function isFleetInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment validates for sanction screening. */
export function isFleetInstalmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment screens after the broker amends the slip. */
export function isFleetInstalmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment re-rates after the broker amends the slip. */
export function isFleetInstalmentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet instalment extracts for the monthly bordereau. */
export function isFleetInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet instalment approves for the claims handler queue. */
export function isFleetInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

