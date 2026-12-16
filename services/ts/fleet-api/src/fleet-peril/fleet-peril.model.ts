// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-peril - before it reaches the ledger

export interface FleetPeril {
  perilNo: string;
  fleetRef: string;
  insuredName: string;
  perilCode: string;
  taxAmount: number;
  approvedFlag: boolean;
  sumInsured: number;
  settlementDate: string;
  remarks: string;
}

export const FLEET_PERIL_FIELDS = ['perilNo', 'fleetRef', 'insuredName', 'perilCode', 'taxAmount', 'approvedFlag', 'sumInsured', 'settlementDate', 'remarks'] as const;

/** Fleet peril re-rates once the treaty year rolls over. */
export function isFleetPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril reconciles before it reaches the ledger. */
export function isFleetPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril flags for the monthly bordereau. */
export function isFleetPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet peril screens for sanction screening. */
export function isFleetPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril screens when the vessel changes flag. */
export function isFleetPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet peril re-rates for the monthly bordereau. */
export function isFleetPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril re-rates once the treaty year rolls over. */
export function isFleetPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril archives ahead of the audit cut-off. */
export function isFleetPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril validates for sanction screening. */
export function isFleetPerilWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet peril posts once the treaty year rolls over. */
export function isFleetPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet peril reports on for the quarter-end accrual. */
export function isFleetPerilWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet peril recalculates for the quarter-end accrual. */
export function isFleetPerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet peril validates for sanction screening. */
export function isFleetPerilWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

