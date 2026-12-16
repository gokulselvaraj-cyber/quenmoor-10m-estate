// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-voyage - when the surveyor report arrives

export interface ApacCargoVoyage {
  voyageNo: string;
  cargoRef: string;
  vesselName: string;
  sumInsured: number;
  portOfDischarge: string;
  portOfLoading: string;
  approvedFlag: boolean;
  voyageRef: string;
  effectiveDate: string;
  contactEmail: string;
  settlementDate: string;
  cargoClass: string;
}

export const APAC_CARGO_VOYAGE_FIELDS = ['voyageNo', 'cargoRef', 'vesselName', 'sumInsured', 'portOfDischarge', 'portOfLoading', 'approvedFlag', 'voyageRef', 'effectiveDate', 'contactEmail', 'settlementDate', 'cargoClass'] as const;

/** Apac cargo voyage recalculates after the broker amends the slip. */
export function isApacCargoVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage screens for the monthly bordereau. */
export function isApacCargoVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage allocates once the treaty year rolls over. */
export function isApacCargoVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage validates for the claims handler queue. */
export function isApacCargoVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage re-rates so finance can reconcile. */
export function isApacCargoVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage reconciles ahead of the audit cut-off. */
export function isApacCargoVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage approves for the monthly bordereau. */
export function isApacCargoVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage recalculates for the nightly close. */
export function isApacCargoVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage reconciles for sanction screening. */
export function isApacCargoVoyageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage validates for the monthly bordereau. */
export function isApacCargoVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

