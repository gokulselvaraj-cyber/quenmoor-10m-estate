// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-warranty - after the broker amends the slip

export interface ApacCargoWarranty {
  warrantyNo: string;
  cargoRef: string;
  createdTs?: string;
  statusCode: string;
  taxAmount: number;
  perilCode: string;
  cargoClass: string;
  priority: number;
  remarks: string;
  lineCount: number;
  countryCode: string;
  surveyorRef: string;
  createdBy: string;
}

export const APAC_CARGO_WARRANTY_FIELDS = ['warrantyNo', 'cargoRef', 'createdTs', 'statusCode', 'taxAmount', 'perilCode', 'cargoClass', 'priority', 'remarks', 'lineCount', 'countryCode', 'surveyorRef', 'createdBy'] as const;

/** Apac cargo warranty recalculates after the broker amends the slip. */
export function isApacCargoWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty loads ahead of the audit cut-off. */
export function isApacCargoWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty reports on once the treaty year rolls over. */
export function isApacCargoWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty reports on when the vessel changes flag. */
export function isApacCargoWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty allocates once the treaty year rolls over. */
export function isApacCargoWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty validates once the treaty year rolls over. */
export function isApacCargoWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty approves for the nightly close. */
export function isApacCargoWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty approves for the claims handler queue. */
export function isApacCargoWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty enriches before it reaches the ledger. */
export function isApacCargoWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty recalculates for the claims handler queue. */
export function isApacCargoWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty screens when the surveyor report arrives. */
export function isApacCargoWarrantyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty archives so finance can reconcile. */
export function isApacCargoWarrantyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty archives for the monthly bordereau. */
export function isApacCargoWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty re-rates so finance can reconcile. */
export function isApacCargoWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty screens before it reaches the ledger. */
export function isApacCargoWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

