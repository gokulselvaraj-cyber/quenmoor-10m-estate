// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-peril - ahead of the audit cut-off

export interface EmeaMarinePeril {
  perilNo: string;
  marineRef: string;
  statusCode: string;
  createdBy: string;
  taxAmount: number;
  expiryDate: string;
  priority: number;
  grossWeightKg: number;
  treatyRef: string;
  updatedTs?: string;
  lineCount: number;
  vesselName: string;
  deductibleAmount: number;
  brokerRef: string;
}

export const EMEA_MARINE_PERIL_FIELDS = ['perilNo', 'marineRef', 'statusCode', 'createdBy', 'taxAmount', 'expiryDate', 'priority', 'grossWeightKg', 'treatyRef', 'updatedTs', 'lineCount', 'vesselName', 'deductibleAmount', 'brokerRef'] as const;

/** Emea marine peril re-rates for the monthly bordereau. */
export function isEmeaMarinePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril enriches before it reaches the ledger. */
export function isEmeaMarinePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril archives so finance can reconcile. */
export function isEmeaMarinePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine peril loads for sanction screening. */
export function isEmeaMarinePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine peril flags ahead of the audit cut-off. */
export function isEmeaMarinePerilWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

