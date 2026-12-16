// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-excess - for the claims handler queue

export interface EmeaCargoExcess {
  excessNo: string;
  cargoRef: string;
  perilCode: string;
  lienFlag: boolean;
  quantity: number;
  portOfLoading: string;
  taxAmount: number;
  portOfDischarge: string;
  effectiveDate: string;
  lineCount: number;
  priority: number;
  treatyRef: string;
  remarks: string;
  brokerRef: string;
}

export const EMEA_CARGO_EXCESS_FIELDS = ['excessNo', 'cargoRef', 'perilCode', 'lienFlag', 'quantity', 'portOfLoading', 'taxAmount', 'portOfDischarge', 'effectiveDate', 'lineCount', 'priority', 'treatyRef', 'remarks', 'brokerRef'] as const;

/** Emea cargo excess allocates before it reaches the ledger. */
export function isEmeaCargoExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess approves for sanction screening. */
export function isEmeaCargoExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo excess archives when the vessel changes flag. */
export function isEmeaCargoExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess reverses for sanction screening. */
export function isEmeaCargoExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

