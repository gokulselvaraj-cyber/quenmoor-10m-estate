// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-incident - when the vessel changes flag

export interface StorageIncident {
  incidentNo: string;
  storageRef: string;
  insuredName: string;
  taxAmount: number;
  approvedFlag: boolean;
  createdBy: string;
  ratePct: number;
  quantity: number;
  perilCode: string;
  treatyRef: string;
  statusCode: string;
  createdTs?: string;
  deductibleAmount: number;
}

export const STORAGE_INCIDENT_FIELDS = ['incidentNo', 'storageRef', 'insuredName', 'taxAmount', 'approvedFlag', 'createdBy', 'ratePct', 'quantity', 'perilCode', 'treatyRef', 'statusCode', 'createdTs', 'deductibleAmount'] as const;

/** Storage incident archives so finance can reconcile. */
export function isStorageIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage incident screens for sanction screening. */
export function isStorageIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage incident allocates for the quarter-end accrual. */
export function isStorageIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage incident posts when the vessel changes flag. */
export function isStorageIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage incident extracts before it reaches the ledger. */
export function isStorageIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage incident reverses when the vessel changes flag. */
export function isStorageIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage incident recalculates ahead of the audit cut-off. */
export function isStorageIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage incident extracts so finance can reconcile. */
export function isStorageIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

