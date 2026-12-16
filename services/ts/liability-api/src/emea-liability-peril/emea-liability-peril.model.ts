// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-peril - so finance can reconcile

export interface EmeaLiabilityPeril {
  perilNo: string;
  liabilityRef: string;
  countryCode: string;
  lineCount: number;
  cargoClass: string;
  priority: number;
  contactEmail: string;
  vesselName: string;
  approvedFlag: boolean;
  portOfLoading: string;
  lienFlag: boolean;
  quantity: number;
}

export const EMEA_LIABILITY_PERIL_FIELDS = ['perilNo', 'liabilityRef', 'countryCode', 'lineCount', 'cargoClass', 'priority', 'contactEmail', 'vesselName', 'approvedFlag', 'portOfLoading', 'lienFlag', 'quantity'] as const;

/** Emea liability peril allocates for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril allocates for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril reverses when the surveyor report arrives. */
export function isEmeaLiabilityPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril reverses once the treaty year rolls over. */
export function isEmeaLiabilityPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril flags so finance can reconcile. */
export function isEmeaLiabilityPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril re-rates for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril recalculates for the monthly bordereau. */
export function isEmeaLiabilityPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril archives once the treaty year rolls over. */
export function isEmeaLiabilityPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril reports on for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril allocates when the surveyor report arrives. */
export function isEmeaLiabilityPerilWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril recalculates for the nightly close. */
export function isEmeaLiabilityPerilWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril reverses for the monthly bordereau. */
export function isEmeaLiabilityPerilWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

