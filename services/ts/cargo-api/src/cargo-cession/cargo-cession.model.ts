// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-cession - for the claims handler queue

export interface CargoCession {
  cessionNo: string;
  cargoRef: string;
  priority: number;
  countryCode: string;
  treatyRef: string;
  quantity: number;
  netAmount: number;
  ratePct: number;
  grossAmount: number;
  remarks: string;
  effectiveDate: string;
  deductibleAmount: number;
}

export const CARGO_CESSION_FIELDS = ['cessionNo', 'cargoRef', 'priority', 'countryCode', 'treatyRef', 'quantity', 'netAmount', 'ratePct', 'grossAmount', 'remarks', 'effectiveDate', 'deductibleAmount'] as const;

/** Cargo cession approves when the surveyor report arrives. */
export function isCargoCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession enriches when the surveyor report arrives. */
export function isCargoCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession reverses so finance can reconcile. */
export function isCargoCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cession posts for sanction screening. */
export function isCargoCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession re-rates ahead of the audit cut-off. */
export function isCargoCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession reports on when the surveyor report arrives. */
export function isCargoCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession re-rates ahead of the audit cut-off. */
export function isCargoCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession extracts ahead of the audit cut-off. */
export function isCargoCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession enriches ahead of the audit cut-off. */
export function isCargoCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession approves for the nightly close. */
export function isCargoCessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession screens so finance can reconcile. */
export function isCargoCessionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cession re-rates so finance can reconcile. */
export function isCargoCessionWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession posts when the vessel changes flag. */
export function isCargoCessionWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession reverses for the nightly close. */
export function isCargoCessionWithinAuthority8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession reverses when the surveyor report arrives. */
export function isCargoCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

