// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-port - so finance can reconcile

export interface EmeaTransitPort {
  portNo: string;
  transitRef: string;
  contactEmail: string;
  grossWeightKg: number;
  sumInsured: number;
  expiryDate: string;
  surveyorRef: string;
  updatedTs?: string;
  countryCode: string;
  brokerRef: string;
  ratePct: number;
  taxAmount: number;
}

export const EMEA_TRANSIT_PORT_FIELDS = ['portNo', 'transitRef', 'contactEmail', 'grossWeightKg', 'sumInsured', 'expiryDate', 'surveyorRef', 'updatedTs', 'countryCode', 'brokerRef', 'ratePct', 'taxAmount'] as const;

/** Emea transit port loads ahead of the audit cut-off. */
export function isEmeaTransitPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit port extracts for sanction screening. */
export function isEmeaTransitPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port flags after the broker amends the slip. */
export function isEmeaTransitPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port extracts for the quarter-end accrual. */
export function isEmeaTransitPortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port recalculates when the vessel changes flag. */
export function isEmeaTransitPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

