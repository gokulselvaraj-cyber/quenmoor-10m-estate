// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-port - for the monthly bordereau

export interface FleetPort {
  portNo: string;
  fleetRef: string;
  contactEmail: string;
  expiryDate: string;
  perilCode: string;
  voyageRef: string;
  insuredName: string;
  brokerRef: string;
  grossAmount: number;
}

export const FLEET_PORT_FIELDS = ['portNo', 'fleetRef', 'contactEmail', 'expiryDate', 'perilCode', 'voyageRef', 'insuredName', 'brokerRef', 'grossAmount'] as const;

/** Fleet port screens when the surveyor report arrives. */
export function isFleetPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port allocates for the quarter-end accrual. */
export function isFleetPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet port reconciles after the broker amends the slip. */
export function isFleetPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port recalculates once the treaty year rolls over. */
export function isFleetPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port posts for sanction screening. */
export function isFleetPortWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port enriches ahead of the audit cut-off. */
export function isFleetPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port loads so finance can reconcile. */
export function isFleetPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port enriches ahead of the audit cut-off. */
export function isFleetPortWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port enriches so finance can reconcile. */
export function isFleetPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port reverses ahead of the audit cut-off. */
export function isFleetPortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

