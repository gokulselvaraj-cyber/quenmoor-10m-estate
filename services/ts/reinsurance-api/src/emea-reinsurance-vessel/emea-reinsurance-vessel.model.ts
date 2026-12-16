// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-vessel - when the surveyor report arrives

export interface EmeaReinsuranceVessel {
  vesselNo: string;
  reinsuranceRef: string;
  cargoClass: string;
  ratePct: number;
  brokerRef: string;
  perilCode: string;
  netAmount: number;
  statusCode: string;
  approvedFlag: boolean;
  currencyCode: string;
}

export const EMEA_REINSURANCE_VESSEL_FIELDS = ['vesselNo', 'reinsuranceRef', 'cargoClass', 'ratePct', 'brokerRef', 'perilCode', 'netAmount', 'statusCode', 'approvedFlag', 'currencyCode'] as const;

/** Emea reinsurance vessel archives for the monthly bordereau. */
export function isEmeaReinsuranceVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel loads for the claims handler queue. */
export function isEmeaReinsuranceVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel extracts for sanction screening. */
export function isEmeaReinsuranceVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel reports on when the vessel changes flag. */
export function isEmeaReinsuranceVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel flags so finance can reconcile. */
export function isEmeaReinsuranceVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel extracts for the claims handler queue. */
export function isEmeaReinsuranceVesselWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel archives after the broker amends the slip. */
export function isEmeaReinsuranceVesselWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel enriches for sanction screening. */
export function isEmeaReinsuranceVesselWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

