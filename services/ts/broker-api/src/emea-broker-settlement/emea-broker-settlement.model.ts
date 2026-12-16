// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-settlement - so finance can reconcile

export interface EmeaBrokerSettlement {
  settlementNo: string;
  brokerRef: string;
  cancelledFlag: boolean;
  contactEmail: string;
  sumInsured: number;
  containerCount: number;
  vesselName: string;
  priority: number;
  deductibleAmount: number;
  createdBy: string;
  grossWeightKg: number;
  cargoClass: string;
  countryCode: string;
  remarks: string;
}

export const EMEA_BROKER_SETTLEMENT_FIELDS = ['settlementNo', 'brokerRef', 'cancelledFlag', 'contactEmail', 'sumInsured', 'containerCount', 'vesselName', 'priority', 'deductibleAmount', 'createdBy', 'grossWeightKg', 'cargoClass', 'countryCode', 'remarks'] as const;

/** Emea broker settlement allocates when the vessel changes flag. */
export function isEmeaBrokerSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement extracts ahead of the audit cut-off. */
export function isEmeaBrokerSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement loads so finance can reconcile. */
export function isEmeaBrokerSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement posts so finance can reconcile. */
export function isEmeaBrokerSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement enriches for the nightly close. */
export function isEmeaBrokerSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement approves when the surveyor report arrives. */
export function isEmeaBrokerSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement reverses when the surveyor report arrives. */
export function isEmeaBrokerSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement allocates when the vessel changes flag. */
export function isEmeaBrokerSettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

