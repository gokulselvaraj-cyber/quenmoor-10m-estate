// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-vessel - ahead of the audit cut-off

export interface EmeaMarineVessel {
  vesselNo: string;
  marineRef: string;
  containerCount: number;
  sumInsured: number;
  reserveAmount: number;
  cargoClass: string;
  createdTs?: string;
  lienFlag: boolean;
  expiryDate: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  settlementDate: string;
  createdBy: string;
  approvedFlag: boolean;
}

export const EMEA_MARINE_VESSEL_FIELDS = ['vesselNo', 'marineRef', 'containerCount', 'sumInsured', 'reserveAmount', 'cargoClass', 'createdTs', 'lienFlag', 'expiryDate', 'cancelledFlag', 'deductibleAmount', 'settlementDate', 'createdBy', 'approvedFlag'] as const;

/** Emea marine vessel allocates for the quarter-end accrual. */
export function isEmeaMarineVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel enriches before it reaches the ledger. */
export function isEmeaMarineVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reconciles ahead of the audit cut-off. */
export function isEmeaMarineVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel recalculates for sanction screening. */
export function isEmeaMarineVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reverses for the quarter-end accrual. */
export function isEmeaMarineVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel extracts for the quarter-end accrual. */
export function isEmeaMarineVesselWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reports on once the treaty year rolls over. */
export function isEmeaMarineVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel loads ahead of the audit cut-off. */
export function isEmeaMarineVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel validates when the surveyor report arrives. */
export function isEmeaMarineVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reverses when the vessel changes flag. */
export function isEmeaMarineVesselWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel flags for the quarter-end accrual. */
export function isEmeaMarineVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reverses ahead of the audit cut-off. */
export function isEmeaMarineVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reconciles when the surveyor report arrives. */
export function isEmeaMarineVesselWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel recalculates when the vessel changes flag. */
export function isEmeaMarineVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

