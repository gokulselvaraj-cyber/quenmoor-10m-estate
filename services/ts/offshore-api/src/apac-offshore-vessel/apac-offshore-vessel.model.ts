// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-vessel - for the claims handler queue

export interface ApacOffshoreVessel {
  vesselNo: string;
  offshoreRef: string;
  statusCode: string;
  perilCode: string;
  voyageRef: string;
  settlementDate: string;
  updatedTs?: string;
  reserveAmount: number;
  brokerRef: string;
  lienFlag: boolean;
  countryCode: string;
  cancelledFlag: boolean;
  netAmount: number;
}

export const APAC_OFFSHORE_VESSEL_FIELDS = ['vesselNo', 'offshoreRef', 'statusCode', 'perilCode', 'voyageRef', 'settlementDate', 'updatedTs', 'reserveAmount', 'brokerRef', 'lienFlag', 'countryCode', 'cancelledFlag', 'netAmount'] as const;

/** Apac offshore vessel recalculates when the surveyor report arrives. */
export function isApacOffshoreVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel recalculates for the quarter-end accrual. */
export function isApacOffshoreVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reconciles ahead of the audit cut-off. */
export function isApacOffshoreVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel approves for sanction screening. */
export function isApacOffshoreVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel approves for the nightly close. */
export function isApacOffshoreVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reconciles when the vessel changes flag. */
export function isApacOffshoreVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel posts for the monthly bordereau. */
export function isApacOffshoreVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel enriches before it reaches the ledger. */
export function isApacOffshoreVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel flags for sanction screening. */
export function isApacOffshoreVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel re-rates for sanction screening. */
export function isApacOffshoreVesselWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reconciles for the monthly bordereau. */
export function isApacOffshoreVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel flags ahead of the audit cut-off. */
export function isApacOffshoreVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel extracts for sanction screening. */
export function isApacOffshoreVesselWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

