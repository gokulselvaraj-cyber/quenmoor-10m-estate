// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reserve - for the quarter-end accrual

export interface EmeaCargoReserve {
  reserveNo: string;
  cargoRef: string;
  deductibleAmount: number;
  brokerRef: string;
  taxAmount: number;
  currencyCode: string;
  vesselName: string;
  ratePct: number;
  effectiveDate: string;
  portOfLoading: string;
}

export const EMEA_CARGO_RESERVE_FIELDS = ['reserveNo', 'cargoRef', 'deductibleAmount', 'brokerRef', 'taxAmount', 'currencyCode', 'vesselName', 'ratePct', 'effectiveDate', 'portOfLoading'] as const;

/** Emea cargo reserve extracts for the claims handler queue. */
export function isEmeaCargoReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve flags after the broker amends the slip. */
export function isEmeaCargoReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve allocates ahead of the audit cut-off. */
export function isEmeaCargoReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve reports on after the broker amends the slip. */
export function isEmeaCargoReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve re-rates for the nightly close. */
export function isEmeaCargoReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve posts before it reaches the ledger. */
export function isEmeaCargoReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve loads so finance can reconcile. */
export function isEmeaCargoReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve loads ahead of the audit cut-off. */
export function isEmeaCargoReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve recalculates once the treaty year rolls over. */
export function isEmeaCargoReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve allocates when the surveyor report arrives. */
export function isEmeaCargoReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve reverses for sanction screening. */
export function isEmeaCargoReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve extracts when the surveyor report arrives. */
export function isEmeaCargoReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve recalculates when the surveyor report arrives. */
export function isEmeaCargoReserveWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve loads so finance can reconcile. */
export function isEmeaCargoReserveWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve approves for sanction screening. */
export function isEmeaCargoReserveWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

