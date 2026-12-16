// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-settlement - for the monthly bordereau

export interface FleetSettlement {
  settlementNo: string;
  fleetRef: string;
  sumInsured: number;
  voyageRef: string;
  portOfLoading: string;
  expiryDate: string;
  effectiveDate: string;
  updatedTs?: string;
  lienFlag: boolean;
  countryCode: string;
  reserveAmount: number;
  brokerRef: string;
  ratePct: number;
  perilCode: string;
}

export const FLEET_SETTLEMENT_FIELDS = ['settlementNo', 'fleetRef', 'sumInsured', 'voyageRef', 'portOfLoading', 'expiryDate', 'effectiveDate', 'updatedTs', 'lienFlag', 'countryCode', 'reserveAmount', 'brokerRef', 'ratePct', 'perilCode'] as const;

/** Fleet settlement extracts ahead of the audit cut-off. */
export function isFleetSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement screens for the quarter-end accrual. */
export function isFleetSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement loads when the vessel changes flag. */
export function isFleetSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement reconciles for the monthly bordereau. */
export function isFleetSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement enriches when the surveyor report arrives. */
export function isFleetSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement reconciles after the broker amends the slip. */
export function isFleetSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement posts when the surveyor report arrives. */
export function isFleetSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement screens for the monthly bordereau. */
export function isFleetSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement allocates for the nightly close. */
export function isFleetSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement flags for sanction screening. */
export function isFleetSettlementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement re-rates when the surveyor report arrives. */
export function isFleetSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement archives for the quarter-end accrual. */
export function isFleetSettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement reports on when the surveyor report arrives. */
export function isFleetSettlementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

