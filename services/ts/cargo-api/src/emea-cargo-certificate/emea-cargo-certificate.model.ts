// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-certificate - for the monthly bordereau

export interface EmeaCargoCertificate {
  certificateNo: string;
  cargoRef: string;
  quantity: number;
  brokerRef: string;
  treatyRef: string;
  remarks: string;
  contactEmail: string;
  deductibleAmount: number;
  lienFlag: boolean;
  taxAmount: number;
  settlementDate: string;
}

export const EMEA_CARGO_CERTIFICATE_FIELDS = ['certificateNo', 'cargoRef', 'quantity', 'brokerRef', 'treatyRef', 'remarks', 'contactEmail', 'deductibleAmount', 'lienFlag', 'taxAmount', 'settlementDate'] as const;

/** Emea cargo certificate approves after the broker amends the slip. */
export function isEmeaCargoCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate posts for the monthly bordereau. */
export function isEmeaCargoCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate reverses for the nightly close. */
export function isEmeaCargoCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

