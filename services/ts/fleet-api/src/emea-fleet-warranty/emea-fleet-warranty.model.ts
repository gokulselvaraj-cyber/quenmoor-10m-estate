// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-warranty - for the monthly bordereau

export interface EmeaFleetWarranty {
  warrantyNo: string;
  fleetRef: string;
  grossWeightKg: number;
  remarks: string;
  containerCount: number;
  currencyCode: string;
  portOfDischarge: string;
  brokerRef: string;
  lineCount: number;
  effectiveDate: string;
  reserveAmount: number;
  treatyRef: string;
  contactEmail: string;
  perilCode: string;
}

export const EMEA_FLEET_WARRANTY_FIELDS = ['warrantyNo', 'fleetRef', 'grossWeightKg', 'remarks', 'containerCount', 'currencyCode', 'portOfDischarge', 'brokerRef', 'lineCount', 'effectiveDate', 'reserveAmount', 'treatyRef', 'contactEmail', 'perilCode'] as const;

/** Emea fleet warranty loads for the monthly bordereau. */
export function isEmeaFleetWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty flags for the nightly close. */
export function isEmeaFleetWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty approves ahead of the audit cut-off. */
export function isEmeaFleetWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty allocates so finance can reconcile. */
export function isEmeaFleetWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty re-rates for the claims handler queue. */
export function isEmeaFleetWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

