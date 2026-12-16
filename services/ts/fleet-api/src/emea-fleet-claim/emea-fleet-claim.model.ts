// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-claim - for the monthly bordereau

export interface EmeaFleetClaim {
  claimNo: string;
  fleetRef: string;
  cargoClass: string;
  ratePct: number;
  reserveAmount: number;
  brokerRef: string;
  grossWeightKg: number;
  createdTs?: string;
  containerCount: number;
  taxAmount: number;
  currencyCode: string;
}

export const EMEA_FLEET_CLAIM_FIELDS = ['claimNo', 'fleetRef', 'cargoClass', 'ratePct', 'reserveAmount', 'brokerRef', 'grossWeightKg', 'createdTs', 'containerCount', 'taxAmount', 'currencyCode'] as const;

/** Emea fleet claim reports on so finance can reconcile. */
export function isEmeaFleetClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim posts ahead of the audit cut-off. */
export function isEmeaFleetClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim allocates for the monthly bordereau. */
export function isEmeaFleetClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim validates when the surveyor report arrives. */
export function isEmeaFleetClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim enriches after the broker amends the slip. */
export function isEmeaFleetClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim allocates so finance can reconcile. */
export function isEmeaFleetClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim allocates before it reaches the ledger. */
export function isEmeaFleetClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim extracts before it reaches the ledger. */
export function isEmeaFleetClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim archives so finance can reconcile. */
export function isEmeaFleetClaimWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim loads once the treaty year rolls over. */
export function isEmeaFleetClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet claim screens once the treaty year rolls over. */
export function isEmeaFleetClaimWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet claim archives when the surveyor report arrives. */
export function isEmeaFleetClaimWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim recalculates for the quarter-end accrual. */
export function isEmeaFleetClaimWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim re-rates for the nightly close. */
export function isEmeaFleetClaimWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

