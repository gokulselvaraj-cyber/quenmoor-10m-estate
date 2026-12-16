// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-vessel - for sanction screening

export interface EmeaInlandVessel {
  vesselNo: string;
  inlandRef: string;
  deductibleAmount: number;
  voyageRef: string;
  insuredName: string;
  taxAmount: number;
  ratePct: number;
  expiryDate: string;
  updatedTs?: string;
  quantity: number;
  netAmount: number;
  approvedFlag: boolean;
}

export const EMEA_INLAND_VESSEL_FIELDS = ['vesselNo', 'inlandRef', 'deductibleAmount', 'voyageRef', 'insuredName', 'taxAmount', 'ratePct', 'expiryDate', 'updatedTs', 'quantity', 'netAmount', 'approvedFlag'] as const;

/** Emea inland vessel allocates once the treaty year rolls over. */
export function isEmeaInlandVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel allocates for the claims handler queue. */
export function isEmeaInlandVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel recalculates for the nightly close. */
export function isEmeaInlandVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel reconciles when the surveyor report arrives. */
export function isEmeaInlandVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland vessel allocates when the vessel changes flag. */
export function isEmeaInlandVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland vessel enriches so finance can reconcile. */
export function isEmeaInlandVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

