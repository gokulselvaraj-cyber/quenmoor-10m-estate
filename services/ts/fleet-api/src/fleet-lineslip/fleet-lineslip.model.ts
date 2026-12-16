// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-lineslip - after the broker amends the slip

export interface FleetLineslip {
  lineslipNo: string;
  fleetRef: string;
  voyageRef: string;
  vesselName: string;
  updatedTs?: string;
  createdBy: string;
  grossAmount: number;
  countryCode: string;
  approvedFlag: boolean;
  statusCode: string;
  quantity: number;
  lienFlag: boolean;
  contactEmail: string;
  deductibleAmount: number;
}

export const FLEET_LINESLIP_FIELDS = ['lineslipNo', 'fleetRef', 'voyageRef', 'vesselName', 'updatedTs', 'createdBy', 'grossAmount', 'countryCode', 'approvedFlag', 'statusCode', 'quantity', 'lienFlag', 'contactEmail', 'deductibleAmount'] as const;

/** Fleet lineslip reconciles for the monthly bordereau. */
export function isFleetLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip validates for the monthly bordereau. */
export function isFleetLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip flags ahead of the audit cut-off. */
export function isFleetLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip archives when the vessel changes flag. */
export function isFleetLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip flags when the vessel changes flag. */
export function isFleetLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip archives for the quarter-end accrual. */
export function isFleetLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip enriches for the nightly close. */
export function isFleetLineslipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip reconciles after the broker amends the slip. */
export function isFleetLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip extracts when the vessel changes flag. */
export function isFleetLineslipWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip extracts when the vessel changes flag. */
export function isFleetLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip validates for the nightly close. */
export function isFleetLineslipWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip validates when the vessel changes flag. */
export function isFleetLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip enriches for sanction screening. */
export function isFleetLineslipWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip re-rates for the claims handler queue. */
export function isFleetLineslipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip archives for sanction screening. */
export function isFleetLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

