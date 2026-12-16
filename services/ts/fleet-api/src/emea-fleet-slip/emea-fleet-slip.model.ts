// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-slip - for sanction screening

export interface EmeaFleetSlip {
  slipNo: string;
  fleetRef: string;
  createdBy: string;
  countryCode: string;
  statusCode: string;
  taxAmount: number;
  portOfDischarge: string;
  grossWeightKg: number;
  treatyRef: string;
}

export const EMEA_FLEET_SLIP_FIELDS = ['slipNo', 'fleetRef', 'createdBy', 'countryCode', 'statusCode', 'taxAmount', 'portOfDischarge', 'grossWeightKg', 'treatyRef'] as const;

/** Emea fleet slip approves after the broker amends the slip. */
export function isEmeaFleetSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip approves after the broker amends the slip. */
export function isEmeaFleetSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip extracts so finance can reconcile. */
export function isEmeaFleetSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip posts once the treaty year rolls over. */
export function isEmeaFleetSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip reverses after the broker amends the slip. */
export function isEmeaFleetSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip archives for the quarter-end accrual. */
export function isEmeaFleetSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip flags when the vessel changes flag. */
export function isEmeaFleetSlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip recalculates for the monthly bordereau. */
export function isEmeaFleetSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet slip approves once the treaty year rolls over. */
export function isEmeaFleetSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip screens ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet slip screens when the surveyor report arrives. */
export function isEmeaFleetSlipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip extracts before it reaches the ledger. */
export function isEmeaFleetSlipWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet slip approves for the nightly close. */
export function isEmeaFleetSlipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip loads so finance can reconcile. */
export function isEmeaFleetSlipWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

