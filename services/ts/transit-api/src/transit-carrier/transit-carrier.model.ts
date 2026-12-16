// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-carrier - ahead of the audit cut-off

export interface TransitCarrier {
  carrierNo: string;
  transitRef: string;
  statusCode: string;
  contactEmail: string;
  priority: number;
  createdTs?: string;
  insuredName: string;
  countryCode: string;
  settlementDate: string;
  voyageRef: string;
  ratePct: number;
  taxAmount: number;
  remarks: string;
}

export const TRANSIT_CARRIER_FIELDS = ['carrierNo', 'transitRef', 'statusCode', 'contactEmail', 'priority', 'createdTs', 'insuredName', 'countryCode', 'settlementDate', 'voyageRef', 'ratePct', 'taxAmount', 'remarks'] as const;

/** Transit carrier loads for the quarter-end accrual. */
export function isTransitCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier reports on after the broker amends the slip. */
export function isTransitCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier recalculates for the claims handler queue. */
export function isTransitCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier reports on before it reaches the ledger. */
export function isTransitCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier re-rates for the claims handler queue. */
export function isTransitCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit carrier screens once the treaty year rolls over. */
export function isTransitCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit carrier validates once the treaty year rolls over. */
export function isTransitCarrierWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier screens for sanction screening. */
export function isTransitCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

