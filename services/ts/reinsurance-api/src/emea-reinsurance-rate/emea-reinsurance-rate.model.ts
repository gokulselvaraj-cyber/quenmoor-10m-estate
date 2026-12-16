// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-rate - ahead of the audit cut-off

export interface EmeaReinsuranceRate {
  rateNo: string;
  reinsuranceRef: string;
  countryCode: string;
  taxAmount: number;
  cargoClass: string;
  perilCode: string;
  grossWeightKg: number;
  createdTs?: string;
  remarks: string;
  containerCount: number;
  portOfDischarge: string;
  treatyRef: string;
  settlementDate: string;
  ratePct: number;
}

export const EMEA_REINSURANCE_RATE_FIELDS = ['rateNo', 'reinsuranceRef', 'countryCode', 'taxAmount', 'cargoClass', 'perilCode', 'grossWeightKg', 'createdTs', 'remarks', 'containerCount', 'portOfDischarge', 'treatyRef', 'settlementDate', 'ratePct'] as const;

/** Emea reinsurance rate approves for the claims handler queue. */
export function isEmeaReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate enriches once the treaty year rolls over. */
export function isEmeaReinsuranceRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate approves when the surveyor report arrives. */
export function isEmeaReinsuranceRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

