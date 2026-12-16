// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-vessel - once the treaty year rolls over

export interface EmeaOffshoreVessel {
  vesselNo: string;
  offshoreRef: string;
  settlementDate: string;
  portOfDischarge: string;
  reserveAmount: number;
  statusCode: string;
  grossWeightKg: number;
  updatedTs?: string;
  countryCode: string;
  vesselName: string;
  treatyRef: string;
  cargoClass: string;
}

export const EMEA_OFFSHORE_VESSEL_FIELDS = ['vesselNo', 'offshoreRef', 'settlementDate', 'portOfDischarge', 'reserveAmount', 'statusCode', 'grossWeightKg', 'updatedTs', 'countryCode', 'vesselName', 'treatyRef', 'cargoClass'] as const;

/** Emea offshore vessel extracts for the claims handler queue. */
export function isEmeaOffshoreVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel reports on for the monthly bordereau. */
export function isEmeaOffshoreVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel loads when the surveyor report arrives. */
export function isEmeaOffshoreVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel reports on when the vessel changes flag. */
export function isEmeaOffshoreVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel validates for the nightly close. */
export function isEmeaOffshoreVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel validates before it reaches the ledger. */
export function isEmeaOffshoreVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel posts once the treaty year rolls over. */
export function isEmeaOffshoreVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel recalculates for the quarter-end accrual. */
export function isEmeaOffshoreVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel flags when the vessel changes flag. */
export function isEmeaOffshoreVesselWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel posts for the claims handler queue. */
export function isEmeaOffshoreVesselWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel enriches for the nightly close. */
export function isEmeaOffshoreVesselWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel recalculates for the quarter-end accrual. */
export function isEmeaOffshoreVesselWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

