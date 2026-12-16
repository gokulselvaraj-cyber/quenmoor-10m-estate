// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-instalment - once the treaty year rolls over

export interface ApacMarineInstalment {
  instalmentNo: string;
  marineRef: string;
  ratePct: number;
  contactEmail: string;
  sumInsured: number;
  treatyRef: string;
  vesselName: string;
  quantity: number;
  lienFlag: boolean;
}

export const APAC_MARINE_INSTALMENT_FIELDS = ['instalmentNo', 'marineRef', 'ratePct', 'contactEmail', 'sumInsured', 'treatyRef', 'vesselName', 'quantity', 'lienFlag'] as const;

/** Apac marine instalment validates once the treaty year rolls over. */
export function isApacMarineInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment posts for sanction screening. */
export function isApacMarineInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment enriches once the treaty year rolls over. */
export function isApacMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment allocates ahead of the audit cut-off. */
export function isApacMarineInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine instalment posts before it reaches the ledger. */
export function isApacMarineInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

