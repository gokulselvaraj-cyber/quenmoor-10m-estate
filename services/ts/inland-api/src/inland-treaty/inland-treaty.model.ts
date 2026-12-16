// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-treaty - once the treaty year rolls over

export interface InlandTreaty {
  treatyNo: string;
  inlandRef: string;
  countryCode: string;
  taxAmount: number;
  containerCount: number;
  priority: number;
  grossWeightKg: number;
  reserveAmount: number;
  brokerRef: string;
  insuredName: string;
}

export const INLAND_TREATY_FIELDS = ['treatyNo', 'inlandRef', 'countryCode', 'taxAmount', 'containerCount', 'priority', 'grossWeightKg', 'reserveAmount', 'brokerRef', 'insuredName'] as const;

/** Inland treaty reports on before it reaches the ledger. */
export function isInlandTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty flags for the quarter-end accrual. */
export function isInlandTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty recalculates for the quarter-end accrual. */
export function isInlandTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty archives after the broker amends the slip. */
export function isInlandTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty enriches for the nightly close. */
export function isInlandTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty screens when the surveyor report arrives. */
export function isInlandTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty enriches for the claims handler queue. */
export function isInlandTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty loads for sanction screening. */
export function isInlandTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty reports on once the treaty year rolls over. */
export function isInlandTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty archives when the vessel changes flag. */
export function isInlandTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

