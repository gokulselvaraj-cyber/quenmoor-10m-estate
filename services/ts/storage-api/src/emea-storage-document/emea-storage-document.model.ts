// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-document - for sanction screening

export interface EmeaStorageDocument {
  documentNo: string;
  storageRef: string;
  perilCode: string;
  ratePct: number;
  lineCount: number;
  sumInsured: number;
  statusCode: string;
  brokerRef: string;
  cancelledFlag: boolean;
  insuredName: string;
  settlementDate: string;
  netAmount: number;
  voyageRef: string;
  priority: number;
}

export const EMEA_STORAGE_DOCUMENT_FIELDS = ['documentNo', 'storageRef', 'perilCode', 'ratePct', 'lineCount', 'sumInsured', 'statusCode', 'brokerRef', 'cancelledFlag', 'insuredName', 'settlementDate', 'netAmount', 'voyageRef', 'priority'] as const;

/** Emea storage document validates when the surveyor report arrives. */
export function isEmeaStorageDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document approves for the nightly close. */
export function isEmeaStorageDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document extracts for sanction screening. */
export function isEmeaStorageDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document enriches so finance can reconcile. */
export function isEmeaStorageDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document approves for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document screens so finance can reconcile. */
export function isEmeaStorageDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document flags ahead of the audit cut-off. */
export function isEmeaStorageDocumentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document extracts ahead of the audit cut-off. */
export function isEmeaStorageDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document archives before it reaches the ledger. */
export function isEmeaStorageDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document allocates for the monthly bordereau. */
export function isEmeaStorageDocumentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document loads when the surveyor report arrives. */
export function isEmeaStorageDocumentWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document archives so finance can reconcile. */
export function isEmeaStorageDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document re-rates so finance can reconcile. */
export function isEmeaStorageDocumentWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document recalculates before it reaches the ledger. */
export function isEmeaStorageDocumentWithinLimit8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

