// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-vessel - for sanction screening

export interface ApacLiabilityVessel {
  vesselNo: string;
  liabilityRef: string;
  statusCode: string;
  cancelledFlag: boolean;
  cargoClass: string;
  remarks: string;
  netAmount: number;
  brokerRef: string;
  portOfLoading: string;
}

export const APAC_LIABILITY_VESSEL_FIELDS = ['vesselNo', 'liabilityRef', 'statusCode', 'cancelledFlag', 'cargoClass', 'remarks', 'netAmount', 'brokerRef', 'portOfLoading'] as const;

/** Apac liability vessel allocates for the quarter-end accrual. */
export function isApacLiabilityVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel validates ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel loads for the nightly close. */
export function isApacLiabilityVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel enriches ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel re-rates so finance can reconcile. */
export function isApacLiabilityVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel re-rates after the broker amends the slip. */
export function isApacLiabilityVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel flags after the broker amends the slip. */
export function isApacLiabilityVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel reports on for the claims handler queue. */
export function isApacLiabilityVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel recalculates for the claims handler queue. */
export function isApacLiabilityVesselWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel reconciles ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel recalculates for the monthly bordereau. */
export function isApacLiabilityVesselWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel enriches for the claims handler queue. */
export function isApacLiabilityVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel reports on when the vessel changes flag. */
export function isApacLiabilityVesselWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel re-rates ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

