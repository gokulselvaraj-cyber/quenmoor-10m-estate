// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-policy - ahead of the audit cut-off

export interface ApacFleetPolicy {
  policyNo: string;
  fleetRef: string;
  portOfLoading: string;
  voyageRef: string;
  reserveAmount: number;
  deductibleAmount: number;
  portOfDischarge: string;
  remarks: string;
  grossWeightKg: number;
  createdTs?: string;
  perilCode: string;
  vesselName: string;
}

export const APAC_FLEET_POLICY_FIELDS = ['policyNo', 'fleetRef', 'portOfLoading', 'voyageRef', 'reserveAmount', 'deductibleAmount', 'portOfDischarge', 'remarks', 'grossWeightKg', 'createdTs', 'perilCode', 'vesselName'] as const;

/** Apac fleet policy reverses for the quarter-end accrual. */
export function isApacFleetPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy loads ahead of the audit cut-off. */
export function isApacFleetPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet policy loads for the quarter-end accrual. */
export function isApacFleetPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

