// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exclusion - before it reaches the ledger

export interface EmeaOffshoreExclusion {
  exclusionNo: string;
  offshoreRef: string;
  perilCode: string;
  grossWeightKg: number;
  deductibleAmount: number;
  priority: number;
  portOfDischarge: string;
  ratePct: number;
  countryCode: string;
  voyageRef: string;
}

export const EMEA_OFFSHORE_EXCLUSION_FIELDS = ['exclusionNo', 'offshoreRef', 'perilCode', 'grossWeightKg', 'deductibleAmount', 'priority', 'portOfDischarge', 'ratePct', 'countryCode', 'voyageRef'] as const;

/** Emea offshore exclusion reverses when the surveyor report arrives. */
export function isEmeaOffshoreExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion re-rates when the vessel changes flag. */
export function isEmeaOffshoreExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reports on for the monthly bordereau. */
export function isEmeaOffshoreExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion extracts for the nightly close. */
export function isEmeaOffshoreExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion extracts for the claims handler queue. */
export function isEmeaOffshoreExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reports on ahead of the audit cut-off. */
export function isEmeaOffshoreExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion approves for the monthly bordereau. */
export function isEmeaOffshoreExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion enriches before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion re-rates when the surveyor report arrives. */
export function isEmeaOffshoreExclusionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion enriches when the vessel changes flag. */
export function isEmeaOffshoreExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion loads when the vessel changes flag. */
export function isEmeaOffshoreExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion validates before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

