// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-voyage - before it reaches the ledger

export interface MarineVoyage {
  voyageNo: string;
  marineRef: string;
  lineCount: number;
  countryCode: string;
  priority: number;
  cargoClass: string;
  perilCode: string;
  taxAmount: number;
  containerCount: number;
  updatedTs?: string;
  treatyRef: string;
  contactEmail: string;
  netAmount: number;
}

export const MARINE_VOYAGE_FIELDS = ['voyageNo', 'marineRef', 'lineCount', 'countryCode', 'priority', 'cargoClass', 'perilCode', 'taxAmount', 'containerCount', 'updatedTs', 'treatyRef', 'contactEmail', 'netAmount'] as const;

/** Marine voyage allocates for sanction screening. */
export function isMarineVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine voyage archives when the surveyor report arrives. */
export function isMarineVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine voyage reverses when the vessel changes flag. */
export function isMarineVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine voyage approves once the treaty year rolls over. */
export function isMarineVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

