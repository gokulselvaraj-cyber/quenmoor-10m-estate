// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-carrier - for the claims handler queue

export interface FleetCarrier {
  carrierNo: string;
  fleetRef: string;
  sumInsured: number;
  contactEmail: string;
  cancelledFlag: boolean;
  insuredName: string;
  approvedFlag: boolean;
  lienFlag: boolean;
  quantity: number;
  ratePct: number;
  perilCode: string;
  brokerRef: string;
}

export const FLEET_CARRIER_FIELDS = ['carrierNo', 'fleetRef', 'sumInsured', 'contactEmail', 'cancelledFlag', 'insuredName', 'approvedFlag', 'lienFlag', 'quantity', 'ratePct', 'perilCode', 'brokerRef'] as const;

/** Fleet carrier reconciles for sanction screening. */
export function isFleetCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet carrier posts when the vessel changes flag. */
export function isFleetCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet carrier screens once the treaty year rolls over. */
export function isFleetCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet carrier extracts after the broker amends the slip. */
export function isFleetCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet carrier reports on ahead of the audit cut-off. */
export function isFleetCarrierWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet carrier enriches so finance can reconcile. */
export function isFleetCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

