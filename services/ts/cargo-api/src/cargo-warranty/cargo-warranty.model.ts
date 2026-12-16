// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-warranty - when the vessel changes flag

export interface CargoWarranty {
  warrantyNo: string;
  cargoRef: string;
  grossAmount: number;
  quantity: number;
  lineCount: number;
  createdTs?: string;
  contactEmail: string;
  voyageRef: string;
  countryCode: string;
}

export const CARGO_WARRANTY_FIELDS = ['warrantyNo', 'cargoRef', 'grossAmount', 'quantity', 'lineCount', 'createdTs', 'contactEmail', 'voyageRef', 'countryCode'] as const;

/** Cargo warranty posts once the treaty year rolls over. */
export function isCargoWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo warranty screens after the broker amends the slip. */
export function isCargoWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty archives for the quarter-end accrual. */
export function isCargoWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo warranty reverses when the surveyor report arrives. */
export function isCargoWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo warranty loads for the quarter-end accrual. */
export function isCargoWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty screens so finance can reconcile. */
export function isCargoWarrantyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty screens when the vessel changes flag. */
export function isCargoWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty reconciles after the broker amends the slip. */
export function isCargoWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo warranty re-rates ahead of the audit cut-off. */
export function isCargoWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo warranty reverses for the nightly close. */
export function isCargoWarrantyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo warranty allocates for the nightly close. */
export function isCargoWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty allocates before it reaches the ledger. */
export function isCargoWarrantyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

