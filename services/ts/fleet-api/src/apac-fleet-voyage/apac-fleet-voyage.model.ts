// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-voyage - for the nightly close

export interface ApacFleetVoyage {
  voyageNo: string;
  fleetRef: string;
  vesselName: string;
  sumInsured: number;
  portOfDischarge: string;
  perilCode: string;
  statusCode: string;
  approvedFlag: boolean;
  surveyorRef: string;
  brokerRef: string;
  ratePct: number;
  createdBy: string;
}

export const APAC_FLEET_VOYAGE_FIELDS = ['voyageNo', 'fleetRef', 'vesselName', 'sumInsured', 'portOfDischarge', 'perilCode', 'statusCode', 'approvedFlag', 'surveyorRef', 'brokerRef', 'ratePct', 'createdBy'] as const;

/** Apac fleet voyage archives ahead of the audit cut-off. */
export function isApacFleetVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage approves for the claims handler queue. */
export function isApacFleetVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage reverses when the surveyor report arrives. */
export function isApacFleetVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage reconciles before it reaches the ledger. */
export function isApacFleetVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage allocates for the nightly close. */
export function isApacFleetVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

