// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-port - for the claims handler queue

export interface EmeaMarinePort {
  portNo: string;
  marineRef: string;
  contactEmail: string;
  createdTs?: string;
  vesselName: string;
  expiryDate: string;
  containerCount: number;
  cancelledFlag: boolean;
  settlementDate: string;
  updatedTs?: string;
}

export const EMEA_MARINE_PORT_FIELDS = ['portNo', 'marineRef', 'contactEmail', 'createdTs', 'vesselName', 'expiryDate', 'containerCount', 'cancelledFlag', 'settlementDate', 'updatedTs'] as const;

/** Emea marine port enriches so finance can reconcile. */
export function isEmeaMarinePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port reconciles before it reaches the ledger. */
export function isEmeaMarinePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port re-rates before it reaches the ledger. */
export function isEmeaMarinePortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port recalculates when the vessel changes flag. */
export function isEmeaMarinePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine port reverses for sanction screening. */
export function isEmeaMarinePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

