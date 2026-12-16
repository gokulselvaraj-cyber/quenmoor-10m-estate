// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-cession - before it reaches the ledger

export interface MarineCession {
  cessionNo: string;
  marineRef: string;
  lineCount: number;
  createdBy: string;
  containerCount: number;
  ratePct: number;
  contactEmail: string;
  portOfDischarge: string;
  remarks: string;
  perilCode: string;
}

export const MARINE_CESSION_FIELDS = ['cessionNo', 'marineRef', 'lineCount', 'createdBy', 'containerCount', 'ratePct', 'contactEmail', 'portOfDischarge', 'remarks', 'perilCode'] as const;

/** Marine cession screens for the nightly close. */
export function isMarineCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cession loads ahead of the audit cut-off. */
export function isMarineCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cession posts for the claims handler queue. */
export function isMarineCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cession validates for sanction screening. */
export function isMarineCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cession recalculates when the surveyor report arrives. */
export function isMarineCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cession extracts for the monthly bordereau. */
export function isMarineCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cession enriches for the quarter-end accrual. */
export function isMarineCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cession flags when the surveyor report arrives. */
export function isMarineCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cession reconciles ahead of the audit cut-off. */
export function isMarineCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cession archives so finance can reconcile. */
export function isMarineCessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cession reverses for the quarter-end accrual. */
export function isMarineCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cession recalculates so finance can reconcile. */
export function isMarineCessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cession enriches for the nightly close. */
export function isMarineCessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cession loads for the monthly bordereau. */
export function isMarineCessionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cession posts so finance can reconcile. */
export function isMarineCessionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

