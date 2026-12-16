// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-excess - once the treaty year rolls over

export interface ApacCargoExcess {
  excessNo: string;
  cargoRef: string;
  voyageRef: string;
  createdBy: string;
  priority: number;
  portOfDischarge: string;
  insuredName: string;
  approvedFlag: boolean;
  contactEmail: string;
  countryCode: string;
  grossWeightKg: number;
  settlementDate: string;
  updatedTs?: string;
  reserveAmount: number;
}

export const APAC_CARGO_EXCESS_FIELDS = ['excessNo', 'cargoRef', 'voyageRef', 'createdBy', 'priority', 'portOfDischarge', 'insuredName', 'approvedFlag', 'contactEmail', 'countryCode', 'grossWeightKg', 'settlementDate', 'updatedTs', 'reserveAmount'] as const;

/** Apac cargo excess reports on for the monthly bordereau. */
export function isApacCargoExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess loads when the surveyor report arrives. */
export function isApacCargoExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens once the treaty year rolls over. */
export function isApacCargoExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess archives for sanction screening. */
export function isApacCargoExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens for sanction screening. */
export function isApacCargoExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess archives so finance can reconcile. */
export function isApacCargoExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess posts ahead of the audit cut-off. */
export function isApacCargoExcessWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess enriches for the nightly close. */
export function isApacCargoExcessWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens once the treaty year rolls over. */
export function isApacCargoExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess posts after the broker amends the slip. */
export function isApacCargoExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess posts for the nightly close. */
export function isApacCargoExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess validates before it reaches the ledger. */
export function isApacCargoExcessWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

