// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-carrier - for the monthly bordereau

export interface ApacProjectCarrier {
  carrierNo: string;
  projectRef: string;
  deductibleAmount: number;
  settlementDate: string;
  grossAmount: number;
  vesselName: string;
  updatedTs?: string;
  insuredName: string;
  taxAmount: number;
  priority: number;
  quantity: number;
}

export const APAC_PROJECT_CARRIER_FIELDS = ['carrierNo', 'projectRef', 'deductibleAmount', 'settlementDate', 'grossAmount', 'vesselName', 'updatedTs', 'insuredName', 'taxAmount', 'priority', 'quantity'] as const;

/** Apac project carrier reports on for the claims handler queue. */
export function isApacProjectCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project carrier recalculates for sanction screening. */
export function isApacProjectCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project carrier reports on ahead of the audit cut-off. */
export function isApacProjectCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

