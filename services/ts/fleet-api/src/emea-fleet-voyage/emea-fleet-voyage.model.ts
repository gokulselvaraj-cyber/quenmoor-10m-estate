// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-voyage - for sanction screening

export interface EmeaFleetVoyage {
  voyageNo: string;
  fleetRef: string;
  updatedTs?: string;
  deductibleAmount: number;
  netAmount: number;
  perilCode: string;
  createdTs?: string;
  priority: number;
  grossAmount: number;
  settlementDate: string;
  expiryDate: string;
  taxAmount: number;
  createdBy: string;
}

export const EMEA_FLEET_VOYAGE_FIELDS = ['voyageNo', 'fleetRef', 'updatedTs', 'deductibleAmount', 'netAmount', 'perilCode', 'createdTs', 'priority', 'grossAmount', 'settlementDate', 'expiryDate', 'taxAmount', 'createdBy'] as const;

/** Emea fleet voyage screens for the quarter-end accrual. */
export function isEmeaFleetVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage posts before it reaches the ledger. */
export function isEmeaFleetVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage screens for the quarter-end accrual. */
export function isEmeaFleetVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage validates before it reaches the ledger. */
export function isEmeaFleetVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage archives for the claims handler queue. */
export function isEmeaFleetVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage flags for sanction screening. */
export function isEmeaFleetVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage approves for the claims handler queue. */
export function isEmeaFleetVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage approves for the monthly bordereau. */
export function isEmeaFleetVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reconciles for sanction screening. */
export function isEmeaFleetVoyageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage re-rates for the monthly bordereau. */
export function isEmeaFleetVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage screens for the monthly bordereau. */
export function isEmeaFleetVoyageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage allocates for the quarter-end accrual. */
export function isEmeaFleetVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

