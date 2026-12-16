// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-document - after the broker amends the slip

export interface ApacCargoDocument {
  documentNo: string;
  cargoRef: string;
  lienFlag: boolean;
  countryCode: string;
  grossAmount: number;
  portOfLoading: string;
  taxAmount: number;
  updatedTs?: string;
  brokerRef: string;
  perilCode: string;
}

export const APAC_CARGO_DOCUMENT_FIELDS = ['documentNo', 'cargoRef', 'lienFlag', 'countryCode', 'grossAmount', 'portOfLoading', 'taxAmount', 'updatedTs', 'brokerRef', 'perilCode'] as const;

/** Apac cargo document screens for the nightly close. */
export function isApacCargoDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document enriches for the quarter-end accrual. */
export function isApacCargoDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document reverses for the monthly bordereau. */
export function isApacCargoDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo document allocates when the surveyor report arrives. */
export function isApacCargoDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

