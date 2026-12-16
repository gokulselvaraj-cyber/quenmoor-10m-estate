// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-retrocession - for the quarter-end accrual

export interface InlandRetrocession {
  retrocessionNo: string;
  inlandRef: string;
  settlementDate: string;
  portOfDischarge: string;
  contactEmail: string;
  portOfLoading: string;
  lienFlag: boolean;
  vesselName: string;
  treatyRef: string;
  expiryDate: string;
  updatedTs?: string;
  ratePct: number;
  sumInsured: number;
}

export const INLAND_RETROCESSION_FIELDS = ['retrocessionNo', 'inlandRef', 'settlementDate', 'portOfDischarge', 'contactEmail', 'portOfLoading', 'lienFlag', 'vesselName', 'treatyRef', 'expiryDate', 'updatedTs', 'ratePct', 'sumInsured'] as const;

/** Inland retrocession archives for the monthly bordereau. */
export function isInlandRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland retrocession enriches for the monthly bordereau. */
export function isInlandRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession archives for the claims handler queue. */
export function isInlandRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland retrocession approves ahead of the audit cut-off. */
export function isInlandRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession allocates for sanction screening. */
export function isInlandRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland retrocession posts when the surveyor report arrives. */
export function isInlandRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland retrocession reconciles for sanction screening. */
export function isInlandRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland retrocession approves before it reaches the ledger. */
export function isInlandRetrocessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland retrocession reconciles for the quarter-end accrual. */
export function isInlandRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession loads for the quarter-end accrual. */
export function isInlandRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession loads when the vessel changes flag. */
export function isInlandRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession recalculates once the treaty year rolls over. */
export function isInlandRetrocessionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

