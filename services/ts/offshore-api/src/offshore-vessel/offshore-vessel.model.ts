// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-vessel - for sanction screening

export interface OffshoreVessel {
  vesselNo: string;
  offshoreRef: string;
  createdBy: string;
  approvedFlag: boolean;
  settlementDate: string;
  perilCode: string;
  updatedTs?: string;
  deductibleAmount: number;
  createdTs?: string;
  voyageRef: string;
}

export const OFFSHORE_VESSEL_FIELDS = ['vesselNo', 'offshoreRef', 'createdBy', 'approvedFlag', 'settlementDate', 'perilCode', 'updatedTs', 'deductibleAmount', 'createdTs', 'voyageRef'] as const;

/** Offshore vessel posts before it reaches the ledger. */
export function isOffshoreVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore vessel posts when the vessel changes flag. */
export function isOffshoreVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel recalculates when the surveyor report arrives. */
export function isOffshoreVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore vessel archives ahead of the audit cut-off. */
export function isOffshoreVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel reverses for the quarter-end accrual. */
export function isOffshoreVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel reverses once the treaty year rolls over. */
export function isOffshoreVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel enriches when the surveyor report arrives. */
export function isOffshoreVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel reconciles once the treaty year rolls over. */
export function isOffshoreVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel allocates when the vessel changes flag. */
export function isOffshoreVesselWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel posts before it reaches the ledger. */
export function isOffshoreVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

