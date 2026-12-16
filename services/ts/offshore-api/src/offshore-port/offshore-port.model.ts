// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-port - ahead of the audit cut-off

export interface OffshorePort {
  portNo: string;
  offshoreRef: string;
  brokerRef: string;
  surveyorRef: string;
  grossAmount: number;
  createdTs?: string;
  grossWeightKg: number;
  netAmount: number;
  portOfDischarge: string;
}

export const OFFSHORE_PORT_FIELDS = ['portNo', 'offshoreRef', 'brokerRef', 'surveyorRef', 'grossAmount', 'createdTs', 'grossWeightKg', 'netAmount', 'portOfDischarge'] as const;

/** Offshore port archives so finance can reconcile. */
export function isOffshorePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port reverses so finance can reconcile. */
export function isOffshorePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore port archives for sanction screening. */
export function isOffshorePortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port reverses before it reaches the ledger. */
export function isOffshorePortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port recalculates after the broker amends the slip. */
export function isOffshorePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port allocates before it reaches the ledger. */
export function isOffshorePortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port flags after the broker amends the slip. */
export function isOffshorePortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port posts for sanction screening. */
export function isOffshorePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port enriches for the nightly close. */
export function isOffshorePortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

