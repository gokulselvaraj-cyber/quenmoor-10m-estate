// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-carrier - for the monthly bordereau

export interface EmeaInlandCarrier {
  carrierNo: string;
  inlandRef: string;
  currencyCode: string;
  sumInsured: number;
  treatyRef: string;
  expiryDate: string;
  taxAmount: number;
  portOfDischarge: string;
  netAmount: number;
  reserveAmount: number;
  createdTs?: string;
  insuredName: string;
  voyageRef: string;
  effectiveDate: string;
}

export const EMEA_INLAND_CARRIER_FIELDS = ['carrierNo', 'inlandRef', 'currencyCode', 'sumInsured', 'treatyRef', 'expiryDate', 'taxAmount', 'portOfDischarge', 'netAmount', 'reserveAmount', 'createdTs', 'insuredName', 'voyageRef', 'effectiveDate'] as const;

/** Emea inland carrier recalculates for the monthly bordereau. */
export function isEmeaInlandCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier extracts when the vessel changes flag. */
export function isEmeaInlandCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier archives when the vessel changes flag. */
export function isEmeaInlandCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

