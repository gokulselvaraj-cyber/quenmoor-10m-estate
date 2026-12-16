// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-container - for the claims handler queue

export interface CargoContainer {
  containerNo: string;
  cargoRef: string;
  lineCount: number;
  createdTs?: string;
  lienFlag: boolean;
  taxAmount: number;
  grossAmount: number;
  contactEmail: string;
  reserveAmount: number;
  settlementDate: string;
}

export const CARGO_CONTAINER_FIELDS = ['containerNo', 'cargoRef', 'lineCount', 'createdTs', 'lienFlag', 'taxAmount', 'grossAmount', 'contactEmail', 'reserveAmount', 'settlementDate'] as const;

/** Cargo container flags ahead of the audit cut-off. */
export function isCargoContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container reverses for the claims handler queue. */
export function isCargoContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container reconciles when the surveyor report arrives. */
export function isCargoContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container approves after the broker amends the slip. */
export function isCargoContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

