// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-payment - once the treaty year rolls over

export interface EmeaReinsurancePayment {
  paymentNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  lienFlag: boolean;
  vesselName: string;
  netAmount: number;
  portOfLoading: string;
  containerCount: number;
  contactEmail: string;
  brokerRef: string;
  treatyRef: string;
  sumInsured: number;
  taxAmount: number;
}

export const EMEA_REINSURANCE_PAYMENT_FIELDS = ['paymentNo', 'reinsuranceRef', 'settlementDate', 'lienFlag', 'vesselName', 'netAmount', 'portOfLoading', 'containerCount', 'contactEmail', 'brokerRef', 'treatyRef', 'sumInsured', 'taxAmount'] as const;

/** Emea reinsurance payment allocates for the quarter-end accrual. */
export function isEmeaReinsurancePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment reverses for the quarter-end accrual. */
export function isEmeaReinsurancePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment reports on for the nightly close. */
export function isEmeaReinsurancePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment extracts when the surveyor report arrives. */
export function isEmeaReinsurancePaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment approves when the surveyor report arrives. */
export function isEmeaReinsurancePaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment re-rates for the nightly close. */
export function isEmeaReinsurancePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

