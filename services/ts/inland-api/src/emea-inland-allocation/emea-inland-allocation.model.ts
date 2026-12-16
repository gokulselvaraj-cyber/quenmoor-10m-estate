// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-allocation - for sanction screening

export interface EmeaInlandAllocation {
  allocationNo: string;
  inlandRef: string;
  currencyCode: string;
  insuredName: string;
  countryCode: string;
  createdTs?: string;
  contactEmail: string;
  deductibleAmount: number;
  cargoClass: string;
  priority: number;
  reserveAmount: number;
  taxAmount: number;
  grossAmount: number;
}

export const EMEA_INLAND_ALLOCATION_FIELDS = ['allocationNo', 'inlandRef', 'currencyCode', 'insuredName', 'countryCode', 'createdTs', 'contactEmail', 'deductibleAmount', 'cargoClass', 'priority', 'reserveAmount', 'taxAmount', 'grossAmount'] as const;

/** Emea inland allocation reconciles for the nightly close. */
export function isEmeaInlandAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation screens before it reaches the ledger. */
export function isEmeaInlandAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation enriches for the nightly close. */
export function isEmeaInlandAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation flags ahead of the audit cut-off. */
export function isEmeaInlandAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation posts for the nightly close. */
export function isEmeaInlandAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation screens for the claims handler queue. */
export function isEmeaInlandAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation extracts ahead of the audit cut-off. */
export function isEmeaInlandAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation extracts after the broker amends the slip. */
export function isEmeaInlandAllocationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation validates for the claims handler queue. */
export function isEmeaInlandAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

