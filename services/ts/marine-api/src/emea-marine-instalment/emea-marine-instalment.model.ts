// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-instalment - for the nightly close

export interface EmeaMarineInstalment {
  instalmentNo: string;
  marineRef: string;
  voyageRef: string;
  approvedFlag: boolean;
  lineCount: number;
  settlementDate: string;
  cargoClass: string;
  taxAmount: number;
  expiryDate: string;
  effectiveDate: string;
  portOfLoading: string;
  vesselName: string;
}

export const EMEA_MARINE_INSTALMENT_FIELDS = ['instalmentNo', 'marineRef', 'voyageRef', 'approvedFlag', 'lineCount', 'settlementDate', 'cargoClass', 'taxAmount', 'expiryDate', 'effectiveDate', 'portOfLoading', 'vesselName'] as const;

/** Emea marine instalment loads before it reaches the ledger. */
export function isEmeaMarineInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment approves for the claims handler queue. */
export function isEmeaMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment flags after the broker amends the slip. */
export function isEmeaMarineInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment posts when the vessel changes flag. */
export function isEmeaMarineInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment re-rates when the vessel changes flag. */
export function isEmeaMarineInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment reverses before it reaches the ledger. */
export function isEmeaMarineInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment archives for the nightly close. */
export function isEmeaMarineInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment recalculates before it reaches the ledger. */
export function isEmeaMarineInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment loads for sanction screening. */
export function isEmeaMarineInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment screens after the broker amends the slip. */
export function isEmeaMarineInstalmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment enriches ahead of the audit cut-off. */
export function isEmeaMarineInstalmentWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment flags when the vessel changes flag. */
export function isEmeaMarineInstalmentWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment validates ahead of the audit cut-off. */
export function isEmeaMarineInstalmentWithinAppetite7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

