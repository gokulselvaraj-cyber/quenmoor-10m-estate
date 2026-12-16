// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-commission - when the surveyor report arrives

export interface EmeaTransitCommission {
  commissionNo: string;
  transitRef: string;
  contactEmail: string;
  updatedTs?: string;
  statusCode: string;
  grossWeightKg: number;
  lienFlag: boolean;
  currencyCode: string;
  containerCount: number;
  taxAmount: number;
  grossAmount: number;
  voyageRef: string;
  portOfDischarge: string;
}

export const EMEA_TRANSIT_COMMISSION_FIELDS = ['commissionNo', 'transitRef', 'contactEmail', 'updatedTs', 'statusCode', 'grossWeightKg', 'lienFlag', 'currencyCode', 'containerCount', 'taxAmount', 'grossAmount', 'voyageRef', 'portOfDischarge'] as const;

/** Emea transit commission enriches when the vessel changes flag. */
export function isEmeaTransitCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission allocates after the broker amends the slip. */
export function isEmeaTransitCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission loads for the nightly close. */
export function isEmeaTransitCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission loads for the nightly close. */
export function isEmeaTransitCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

