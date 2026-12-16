// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-port - once the treaty year rolls over

export interface ApacFleetPort {
  portNo: string;
  fleetRef: string;
  reserveAmount: number;
  lienFlag: boolean;
  grossAmount: number;
  perilCode: string;
  brokerRef: string;
  vesselName: string;
  sumInsured: number;
  grossWeightKg: number;
}

export const APAC_FLEET_PORT_FIELDS = ['portNo', 'fleetRef', 'reserveAmount', 'lienFlag', 'grossAmount', 'perilCode', 'brokerRef', 'vesselName', 'sumInsured', 'grossWeightKg'] as const;

/** Apac fleet port posts for sanction screening. */
export function isApacFleetPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port enriches after the broker amends the slip. */
export function isApacFleetPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet port approves for the nightly close. */
export function isApacFleetPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet port reverses for the quarter-end accrual. */
export function isApacFleetPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet port recalculates for sanction screening. */
export function isApacFleetPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port re-rates after the broker amends the slip. */
export function isApacFleetPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet port reverses for the nightly close. */
export function isApacFleetPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port validates ahead of the audit cut-off. */
export function isApacFleetPortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port posts for the nightly close. */
export function isApacFleetPortWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet port screens once the treaty year rolls over. */
export function isApacFleetPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port recalculates after the broker amends the slip. */
export function isApacFleetPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

