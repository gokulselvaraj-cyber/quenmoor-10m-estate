// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-depot - ahead of the audit cut-off

export interface EmeaCargoDepot {
  depotNo: string;
  cargoRef: string;
  lineCount: number;
  updatedTs?: string;
  portOfDischarge: string;
  priority: number;
  deductibleAmount: number;
  settlementDate: string;
  cargoClass: string;
  reserveAmount: number;
  grossWeightKg: number;
  effectiveDate: string;
  vesselName: string;
  grossAmount: number;
}

export const EMEA_CARGO_DEPOT_FIELDS = ['depotNo', 'cargoRef', 'lineCount', 'updatedTs', 'portOfDischarge', 'priority', 'deductibleAmount', 'settlementDate', 'cargoClass', 'reserveAmount', 'grossWeightKg', 'effectiveDate', 'vesselName', 'grossAmount'] as const;

/** Emea cargo depot validates when the surveyor report arrives. */
export function isEmeaCargoDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot approves once the treaty year rolls over. */
export function isEmeaCargoDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot recalculates once the treaty year rolls over. */
export function isEmeaCargoDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot validates once the treaty year rolls over. */
export function isEmeaCargoDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reports on once the treaty year rolls over. */
export function isEmeaCargoDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot screens ahead of the audit cut-off. */
export function isEmeaCargoDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reports on for the nightly close. */
export function isEmeaCargoDepotWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reverses once the treaty year rolls over. */
export function isEmeaCargoDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot archives when the vessel changes flag. */
export function isEmeaCargoDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reconciles for the nightly close. */
export function isEmeaCargoDepotWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reports on before it reaches the ledger. */
export function isEmeaCargoDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot approves for the claims handler queue. */
export function isEmeaCargoDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot flags for the monthly bordereau. */
export function isEmeaCargoDepotWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

