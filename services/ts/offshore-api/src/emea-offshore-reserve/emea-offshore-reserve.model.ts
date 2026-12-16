// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reserve - before it reaches the ledger

export interface EmeaOffshoreReserve {
  reserveNo: string;
  offshoreRef: string;
  reserveAmount: number;
  cargoClass: string;
  expiryDate: string;
  surveyorRef: string;
  taxAmount: number;
  contactEmail: string;
  grossAmount: number;
  brokerRef: string;
  currencyCode: string;
  treatyRef: string;
  createdBy: string;
}

export const EMEA_OFFSHORE_RESERVE_FIELDS = ['reserveNo', 'offshoreRef', 'reserveAmount', 'cargoClass', 'expiryDate', 'surveyorRef', 'taxAmount', 'contactEmail', 'grossAmount', 'brokerRef', 'currencyCode', 'treatyRef', 'createdBy'] as const;

/** Emea offshore reserve flags when the surveyor report arrives. */
export function isEmeaOffshoreReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve enriches when the surveyor report arrives. */
export function isEmeaOffshoreReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve posts for the claims handler queue. */
export function isEmeaOffshoreReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve screens when the surveyor report arrives. */
export function isEmeaOffshoreReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve flags for the claims handler queue. */
export function isEmeaOffshoreReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve reports on ahead of the audit cut-off. */
export function isEmeaOffshoreReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

