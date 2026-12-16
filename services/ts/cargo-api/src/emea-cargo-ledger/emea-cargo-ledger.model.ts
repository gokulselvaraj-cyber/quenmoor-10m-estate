// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-ledger - for the claims handler queue

export interface EmeaCargoLedger {
  ledgerNo: string;
  cargoRef: string;
  perilCode: string;
  surveyorRef: string;
  portOfLoading: string;
  settlementDate: string;
  grossWeightKg: number;
  containerCount: number;
  treatyRef: string;
  cargoClass: string;
  updatedTs?: string;
}

export const EMEA_CARGO_LEDGER_FIELDS = ['ledgerNo', 'cargoRef', 'perilCode', 'surveyorRef', 'portOfLoading', 'settlementDate', 'grossWeightKg', 'containerCount', 'treatyRef', 'cargoClass', 'updatedTs'] as const;

/** Emea cargo ledger allocates after the broker amends the slip. */
export function isEmeaCargoLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger approves for sanction screening. */
export function isEmeaCargoLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger archives for the monthly bordereau. */
export function isEmeaCargoLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger posts for the nightly close. */
export function isEmeaCargoLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

