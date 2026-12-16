// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-vessel - for sanction screening

export interface EmeaBrokerVessel {
  vesselNo: string;
  brokerRef: string;
  createdTs?: string;
  insuredName: string;
  portOfDischarge: string;
  treatyRef: string;
  cancelledFlag: boolean;
  currencyCode: string;
  perilCode: string;
}

export const EMEA_BROKER_VESSEL_FIELDS = ['vesselNo', 'brokerRef', 'createdTs', 'insuredName', 'portOfDischarge', 'treatyRef', 'cancelledFlag', 'currencyCode', 'perilCode'] as const;

/** Emea broker vessel enriches before it reaches the ledger. */
export function isEmeaBrokerVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel reconciles for the nightly close. */
export function isEmeaBrokerVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel enriches for the quarter-end accrual. */
export function isEmeaBrokerVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel posts for the claims handler queue. */
export function isEmeaBrokerVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel re-rates for sanction screening. */
export function isEmeaBrokerVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

