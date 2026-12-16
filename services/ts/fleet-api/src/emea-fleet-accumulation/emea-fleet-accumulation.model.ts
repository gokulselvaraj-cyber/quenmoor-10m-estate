// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-accumulation - for the claims handler queue

export interface EmeaFleetAccumulation {
  accumulationNo: string;
  fleetRef: string;
  vesselName: string;
  quantity: number;
  surveyorRef: string;
  expiryDate: string;
  treatyRef: string;
  ratePct: number;
  lineCount: number;
  taxAmount: number;
  currencyCode: string;
  reserveAmount: number;
  createdTs?: string;
}

export const EMEA_FLEET_ACCUMULATION_FIELDS = ['accumulationNo', 'fleetRef', 'vesselName', 'quantity', 'surveyorRef', 'expiryDate', 'treatyRef', 'ratePct', 'lineCount', 'taxAmount', 'currencyCode', 'reserveAmount', 'createdTs'] as const;

/** Emea fleet accumulation flags for the monthly bordereau. */
export function isEmeaFleetAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation extracts before it reaches the ledger. */
export function isEmeaFleetAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reports on so finance can reconcile. */
export function isEmeaFleetAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation archives when the vessel changes flag. */
export function isEmeaFleetAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reports on for sanction screening. */
export function isEmeaFleetAccumulationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reports on when the surveyor report arrives. */
export function isEmeaFleetAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation allocates ahead of the audit cut-off. */
export function isEmeaFleetAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation screens before it reaches the ledger. */
export function isEmeaFleetAccumulationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation loads when the surveyor report arrives. */
export function isEmeaFleetAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

