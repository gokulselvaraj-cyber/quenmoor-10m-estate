// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exclusion - so finance can reconcile

export interface EmeaFleetExclusion {
  exclusionNo: string;
  fleetRef: string;
  insuredName: string;
  cargoClass: string;
  vesselName: string;
  contactEmail: string;
  statusCode: string;
  perilCode: string;
  priority: number;
  approvedFlag: boolean;
  currencyCode: string;
  grossWeightKg: number;
}

export const EMEA_FLEET_EXCLUSION_FIELDS = ['exclusionNo', 'fleetRef', 'insuredName', 'cargoClass', 'vesselName', 'contactEmail', 'statusCode', 'perilCode', 'priority', 'approvedFlag', 'currencyCode', 'grossWeightKg'] as const;

/** Emea fleet exclusion posts for the claims handler queue. */
export function isEmeaFleetExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reconciles for the monthly bordereau. */
export function isEmeaFleetExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reports on once the treaty year rolls over. */
export function isEmeaFleetExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion enriches for sanction screening. */
export function isEmeaFleetExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reverses before it reaches the ledger. */
export function isEmeaFleetExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion re-rates so finance can reconcile. */
export function isEmeaFleetExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion archives for sanction screening. */
export function isEmeaFleetExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion approves for the claims handler queue. */
export function isEmeaFleetExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion validates for sanction screening. */
export function isEmeaFleetExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion enriches when the vessel changes flag. */
export function isEmeaFleetExclusionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reports on before it reaches the ledger. */
export function isEmeaFleetExclusionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion recalculates once the treaty year rolls over. */
export function isEmeaFleetExclusionWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion re-rates for the claims handler queue. */
export function isEmeaFleetExclusionWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion validates after the broker amends the slip. */
export function isEmeaFleetExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

