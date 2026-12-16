// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-peril - for the monthly bordereau

export interface ApacTransitPeril {
  perilNo: string;
  transitRef: string;
  grossAmount: number;
  portOfLoading: string;
  expiryDate: string;
  currencyCode: string;
  surveyorRef: string;
  contactEmail: string;
  taxAmount: number;
  quantity: number;
  grossWeightKg: number;
  reserveAmount: number;
}

export const APAC_TRANSIT_PERIL_FIELDS = ['perilNo', 'transitRef', 'grossAmount', 'portOfLoading', 'expiryDate', 'currencyCode', 'surveyorRef', 'contactEmail', 'taxAmount', 'quantity', 'grossWeightKg', 'reserveAmount'] as const;

/** Apac transit peril enriches when the vessel changes flag. */
export function isApacTransitPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit peril approves for sanction screening. */
export function isApacTransitPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit peril allocates so finance can reconcile. */
export function isApacTransitPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit peril reverses for the monthly bordereau. */
export function isApacTransitPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit peril re-rates when the surveyor report arrives. */
export function isApacTransitPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit peril posts for the claims handler queue. */
export function isApacTransitPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit peril validates for the quarter-end accrual. */
export function isApacTransitPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit peril archives for the quarter-end accrual. */
export function isApacTransitPerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit peril re-rates for the claims handler queue. */
export function isApacTransitPerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

