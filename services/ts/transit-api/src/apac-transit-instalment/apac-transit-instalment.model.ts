// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-instalment - when the vessel changes flag

export interface ApacTransitInstalment {
  instalmentNo: string;
  transitRef: string;
  portOfLoading: string;
  effectiveDate: string;
  currencyCode: string;
  ratePct: number;
  remarks: string;
  cargoClass: string;
  contactEmail: string;
  createdBy: string;
  cancelledFlag: boolean;
  createdTs?: string;
}

export const APAC_TRANSIT_INSTALMENT_FIELDS = ['instalmentNo', 'transitRef', 'portOfLoading', 'effectiveDate', 'currencyCode', 'ratePct', 'remarks', 'cargoClass', 'contactEmail', 'createdBy', 'cancelledFlag', 'createdTs'] as const;

/** Apac transit instalment approves for sanction screening. */
export function isApacTransitInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit instalment posts ahead of the audit cut-off. */
export function isApacTransitInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit instalment validates for the monthly bordereau. */
export function isApacTransitInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment enriches when the vessel changes flag. */
export function isApacTransitInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit instalment reconciles ahead of the audit cut-off. */
export function isApacTransitInstalmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment flags so finance can reconcile. */
export function isApacTransitInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit instalment archives when the vessel changes flag. */
export function isApacTransitInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit instalment reports on once the treaty year rolls over. */
export function isApacTransitInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment approves after the broker amends the slip. */
export function isApacTransitInstalmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit instalment approves after the broker amends the slip. */
export function isApacTransitInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

