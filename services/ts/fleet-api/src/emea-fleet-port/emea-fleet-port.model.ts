// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-port - for the quarter-end accrual

export interface EmeaFleetPort {
  portNo: string;
  fleetRef: string;
  grossAmount: number;
  approvedFlag: boolean;
  netAmount: number;
  updatedTs?: string;
  lineCount: number;
  portOfDischarge: string;
  quantity: number;
  vesselName: string;
  surveyorRef: string;
  contactEmail: string;
  voyageRef: string;
}

export const EMEA_FLEET_PORT_FIELDS = ['portNo', 'fleetRef', 'grossAmount', 'approvedFlag', 'netAmount', 'updatedTs', 'lineCount', 'portOfDischarge', 'quantity', 'vesselName', 'surveyorRef', 'contactEmail', 'voyageRef'] as const;

/** Emea fleet port reconciles before it reaches the ledger. */
export function isEmeaFleetPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port enriches ahead of the audit cut-off. */
export function isEmeaFleetPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port allocates once the treaty year rolls over. */
export function isEmeaFleetPortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet port screens so finance can reconcile. */
export function isEmeaFleetPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port extracts so finance can reconcile. */
export function isEmeaFleetPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port screens once the treaty year rolls over. */
export function isEmeaFleetPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port archives when the surveyor report arrives. */
export function isEmeaFleetPortWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port reconciles ahead of the audit cut-off. */
export function isEmeaFleetPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

