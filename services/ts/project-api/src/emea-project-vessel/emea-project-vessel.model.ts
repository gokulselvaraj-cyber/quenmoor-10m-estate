// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-vessel - ahead of the audit cut-off

export interface EmeaProjectVessel {
  vesselNo: string;
  projectRef: string;
  cancelledFlag: boolean;
  statusCode: string;
  cargoClass: string;
  quantity: number;
  deductibleAmount: number;
  netAmount: number;
  ratePct: number;
  effectiveDate: string;
  grossWeightKg: number;
}

export const EMEA_PROJECT_VESSEL_FIELDS = ['vesselNo', 'projectRef', 'cancelledFlag', 'statusCode', 'cargoClass', 'quantity', 'deductibleAmount', 'netAmount', 'ratePct', 'effectiveDate', 'grossWeightKg'] as const;

/** Emea project vessel screens when the surveyor report arrives. */
export function isEmeaProjectVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel posts for the nightly close. */
export function isEmeaProjectVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project vessel flags after the broker amends the slip. */
export function isEmeaProjectVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel enriches for sanction screening. */
export function isEmeaProjectVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel enriches once the treaty year rolls over. */
export function isEmeaProjectVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel reconciles before it reaches the ledger. */
export function isEmeaProjectVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project vessel posts after the broker amends the slip. */
export function isEmeaProjectVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel enriches for the monthly bordereau. */
export function isEmeaProjectVesselWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel approves when the vessel changes flag. */
export function isEmeaProjectVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

