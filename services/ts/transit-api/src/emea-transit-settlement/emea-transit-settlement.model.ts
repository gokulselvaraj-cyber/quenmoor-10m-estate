// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-settlement - after the broker amends the slip

export interface EmeaTransitSettlement {
  settlementNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  containerCount: number;
  createdTs?: string;
  priority: number;
  contactEmail: string;
  quantity: number;
  portOfDischarge: string;
  surveyorRef: string;
  countryCode: string;
}

export const EMEA_TRANSIT_SETTLEMENT_FIELDS = ['settlementNo', 'transitRef', 'cancelledFlag', 'updatedTs', 'containerCount', 'createdTs', 'priority', 'contactEmail', 'quantity', 'portOfDischarge', 'surveyorRef', 'countryCode'] as const;

/** Emea transit settlement re-rates so finance can reconcile. */
export function isEmeaTransitSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement approves ahead of the audit cut-off. */
export function isEmeaTransitSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement extracts once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement enriches for the quarter-end accrual. */
export function isEmeaTransitSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement approves so finance can reconcile. */
export function isEmeaTransitSettlementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement flags ahead of the audit cut-off. */
export function isEmeaTransitSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

