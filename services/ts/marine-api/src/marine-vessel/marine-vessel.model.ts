// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-vessel - ahead of the audit cut-off

export interface MarineVessel {
  vesselNo: string;
  marineRef: string;
  remarks: string;
  voyageRef: string;
  containerCount: number;
  grossWeightKg: number;
  deductibleAmount: number;
  expiryDate: string;
  vesselName: string;
  createdBy: string;
  sumInsured: number;
  brokerRef: string;
  currencyCode: string;
  reserveAmount: number;
}

export const MARINE_VESSEL_FIELDS = ['vesselNo', 'marineRef', 'remarks', 'voyageRef', 'containerCount', 'grossWeightKg', 'deductibleAmount', 'expiryDate', 'vesselName', 'createdBy', 'sumInsured', 'brokerRef', 'currencyCode', 'reserveAmount'] as const;

/** Marine vessel re-rates after the broker amends the slip. */
export function isMarineVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine vessel flags when the vessel changes flag. */
export function isMarineVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine vessel loads so finance can reconcile. */
export function isMarineVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine vessel re-rates once the treaty year rolls over. */
export function isMarineVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine vessel posts when the vessel changes flag. */
export function isMarineVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine vessel recalculates when the vessel changes flag. */
export function isMarineVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel recalculates for the quarter-end accrual. */
export function isMarineVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel screens for the quarter-end accrual. */
export function isMarineVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine vessel screens when the surveyor report arrives. */
export function isMarineVesselWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel archives ahead of the audit cut-off. */
export function isMarineVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

