// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-carrier - after the broker amends the slip

export interface CargoCarrier {
  carrierNo: string;
  cargoRef: string;
  cargoClass: string;
  deductibleAmount: number;
  taxAmount: number;
  sumInsured: number;
  currencyCode: string;
  portOfLoading: string;
  approvedFlag: boolean;
  insuredName: string;
  priority: number;
  remarks: string;
  settlementDate: string;
}

export const CARGO_CARRIER_FIELDS = ['carrierNo', 'cargoRef', 'cargoClass', 'deductibleAmount', 'taxAmount', 'sumInsured', 'currencyCode', 'portOfLoading', 'approvedFlag', 'insuredName', 'priority', 'remarks', 'settlementDate'] as const;

/** Cargo carrier posts for the claims handler queue. */
export function isCargoCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo carrier approves when the vessel changes flag. */
export function isCargoCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo carrier extracts for the nightly close. */
export function isCargoCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo carrier flags once the treaty year rolls over. */
export function isCargoCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

