// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-hold - for sanction screening

export interface ApacFleetHold {
  holdNo: string;
  fleetRef: string;
  insuredName: string;
  grossAmount: number;
  brokerRef: string;
  surveyorRef: string;
  vesselName: string;
  updatedTs?: string;
  lineCount: number;
  ratePct: number;
  quantity: number;
  remarks: string;
}

export const APAC_FLEET_HOLD_FIELDS = ['holdNo', 'fleetRef', 'insuredName', 'grossAmount', 'brokerRef', 'surveyorRef', 'vesselName', 'updatedTs', 'lineCount', 'ratePct', 'quantity', 'remarks'] as const;

/** Apac fleet hold enriches so finance can reconcile. */
export function isApacFleetHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet hold allocates ahead of the audit cut-off. */
export function isApacFleetHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet hold re-rates for sanction screening. */
export function isApacFleetHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet hold reverses once the treaty year rolls over. */
export function isApacFleetHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

