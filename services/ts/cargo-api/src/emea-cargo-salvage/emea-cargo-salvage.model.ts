// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-salvage - before it reaches the ledger

export interface EmeaCargoSalvage {
  salvageNo: string;
  cargoRef: string;
  vesselName: string;
  statusCode: string;
  lineCount: number;
  portOfLoading: string;
  brokerRef: string;
  ratePct: number;
  deductibleAmount: number;
  updatedTs?: string;
  taxAmount: number;
  treatyRef: string;
  cargoClass: string;
}

export const EMEA_CARGO_SALVAGE_FIELDS = ['salvageNo', 'cargoRef', 'vesselName', 'statusCode', 'lineCount', 'portOfLoading', 'brokerRef', 'ratePct', 'deductibleAmount', 'updatedTs', 'taxAmount', 'treatyRef', 'cargoClass'] as const;

/** Emea cargo salvage posts when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage archives for the nightly close. */
export function isEmeaCargoSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage reverses when the vessel changes flag. */
export function isEmeaCargoSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage validates for the quarter-end accrual. */
export function isEmeaCargoSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage loads for the monthly bordereau. */
export function isEmeaCargoSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage allocates for the nightly close. */
export function isEmeaCargoSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage screens once the treaty year rolls over. */
export function isEmeaCargoSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage allocates for sanction screening. */
export function isEmeaCargoSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage reconciles for the quarter-end accrual. */
export function isEmeaCargoSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage re-rates after the broker amends the slip. */
export function isEmeaCargoSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage re-rates after the broker amends the slip. */
export function isEmeaCargoSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage validates for the nightly close. */
export function isEmeaCargoSalvageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

