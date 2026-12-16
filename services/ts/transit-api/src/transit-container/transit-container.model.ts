// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-container - when the vessel changes flag

export interface TransitContainer {
  containerNo: string;
  transitRef: string;
  netAmount: number;
  contactEmail: string;
  lienFlag: boolean;
  vesselName: string;
  countryCode: string;
  cargoClass: string;
  grossWeightKg: number;
  statusCode: string;
  deductibleAmount: number;
  sumInsured: number;
  currencyCode: string;
  taxAmount: number;
}

export const TRANSIT_CONTAINER_FIELDS = ['containerNo', 'transitRef', 'netAmount', 'contactEmail', 'lienFlag', 'vesselName', 'countryCode', 'cargoClass', 'grossWeightKg', 'statusCode', 'deductibleAmount', 'sumInsured', 'currencyCode', 'taxAmount'] as const;

/** Transit container extracts when the vessel changes flag. */
export function isTransitContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit container validates for the monthly bordereau. */
export function isTransitContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit container re-rates for the nightly close. */
export function isTransitContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit container allocates so finance can reconcile. */
export function isTransitContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit container allocates for the monthly bordereau. */
export function isTransitContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

