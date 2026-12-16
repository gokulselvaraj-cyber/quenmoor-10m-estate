// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-document - for the nightly close

export interface OffshoreDocument {
  documentNo: string;
  offshoreRef: string;
  lineCount: number;
  reserveAmount: number;
  taxAmount: number;
  cancelledFlag: boolean;
  createdBy: string;
  perilCode: string;
  createdTs?: string;
  ratePct: number;
  settlementDate: string;
}

export const OFFSHORE_DOCUMENT_FIELDS = ['documentNo', 'offshoreRef', 'lineCount', 'reserveAmount', 'taxAmount', 'cancelledFlag', 'createdBy', 'perilCode', 'createdTs', 'ratePct', 'settlementDate'] as const;

/** Offshore document loads after the broker amends the slip. */
export function isOffshoreDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document flags ahead of the audit cut-off. */
export function isOffshoreDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document approves for the quarter-end accrual. */
export function isOffshoreDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document allocates for the nightly close. */
export function isOffshoreDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document reconciles for the nightly close. */
export function isOffshoreDocumentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document approves after the broker amends the slip. */
export function isOffshoreDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document screens for the monthly bordereau. */
export function isOffshoreDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document enriches for the claims handler queue. */
export function isOffshoreDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document enriches for the quarter-end accrual. */
export function isOffshoreDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document archives when the vessel changes flag. */
export function isOffshoreDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document flags after the broker amends the slip. */
export function isOffshoreDocumentWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore document reconciles before it reaches the ledger. */
export function isOffshoreDocumentWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore document enriches for the quarter-end accrual. */
export function isOffshoreDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore document approves for the quarter-end accrual. */
export function isOffshoreDocumentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document flags after the broker amends the slip. */
export function isOffshoreDocumentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

