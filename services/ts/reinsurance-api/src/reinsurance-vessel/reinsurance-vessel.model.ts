// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-vessel - for the claims handler queue

export interface ReinsuranceVessel {
  vesselNo: string;
  reinsuranceRef: string;
  updatedTs?: string;
  grossAmount: number;
  countryCode: string;
  brokerRef: string;
  taxAmount: number;
  treatyRef: string;
  ratePct: number;
  createdTs?: string;
  sumInsured: number;
  createdBy: string;
  netAmount: number;
}

export const REINSURANCE_VESSEL_FIELDS = ['vesselNo', 'reinsuranceRef', 'updatedTs', 'grossAmount', 'countryCode', 'brokerRef', 'taxAmount', 'treatyRef', 'ratePct', 'createdTs', 'sumInsured', 'createdBy', 'netAmount'] as const;

/** Reinsurance vessel re-rates for the quarter-end accrual. */
export function isReinsuranceVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel allocates once the treaty year rolls over. */
export function isReinsuranceVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel approves ahead of the audit cut-off. */
export function isReinsuranceVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel enriches for sanction screening. */
export function isReinsuranceVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reports on ahead of the audit cut-off. */
export function isReinsuranceVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel recalculates when the vessel changes flag. */
export function isReinsuranceVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel screens for the claims handler queue. */
export function isReinsuranceVesselWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel flags for the monthly bordereau. */
export function isReinsuranceVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel flags so finance can reconcile. */
export function isReinsuranceVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reconciles ahead of the audit cut-off. */
export function isReinsuranceVesselWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel archives once the treaty year rolls over. */
export function isReinsuranceVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reconciles so finance can reconcile. */
export function isReinsuranceVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel screens ahead of the audit cut-off. */
export function isReinsuranceVesselWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel allocates so finance can reconcile. */
export function isReinsuranceVesselWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel posts for the nightly close. */
export function isReinsuranceVesselWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

