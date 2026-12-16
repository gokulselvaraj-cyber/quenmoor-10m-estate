// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-reconciliation - ahead of the audit cut-off

export interface OffshoreReconciliation {
  reconciliationNo: string;
  offshoreRef: string;
  taxAmount: number;
  perilCode: string;
  netAmount: number;
  surveyorRef: string;
  vesselName: string;
  sumInsured: number;
  statusCode: string;
  lienFlag: boolean;
  contactEmail: string;
  treatyRef: string;
  countryCode: string;
  quantity: number;
}

export const OFFSHORE_RECONCILIATION_FIELDS = ['reconciliationNo', 'offshoreRef', 'taxAmount', 'perilCode', 'netAmount', 'surveyorRef', 'vesselName', 'sumInsured', 'statusCode', 'lienFlag', 'contactEmail', 'treatyRef', 'countryCode', 'quantity'] as const;

/** Offshore reconciliation recalculates once the treaty year rolls over. */
export function isOffshoreReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation reconciles for the claims handler queue. */
export function isOffshoreReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation archives after the broker amends the slip. */
export function isOffshoreReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation enriches after the broker amends the slip. */
export function isOffshoreReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

