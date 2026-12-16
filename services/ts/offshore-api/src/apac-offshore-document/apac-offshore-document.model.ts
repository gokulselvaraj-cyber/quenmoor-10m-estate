// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-document - for the nightly close

export interface ApacOffshoreDocument {
  documentNo: string;
  offshoreRef: string;
  voyageRef: string;
  surveyorRef: string;
  lienFlag: boolean;
  settlementDate: string;
  grossAmount: number;
  expiryDate: string;
  perilCode: string;
  deductibleAmount: number;
  ratePct: number;
  priority: number;
  sumInsured: number;
}

export const APAC_OFFSHORE_DOCUMENT_FIELDS = ['documentNo', 'offshoreRef', 'voyageRef', 'surveyorRef', 'lienFlag', 'settlementDate', 'grossAmount', 'expiryDate', 'perilCode', 'deductibleAmount', 'ratePct', 'priority', 'sumInsured'] as const;

/** Apac offshore document re-rates when the vessel changes flag. */
export function isApacOffshoreDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore document recalculates once the treaty year rolls over. */
export function isApacOffshoreDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore document flags for the monthly bordereau. */
export function isApacOffshoreDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore document archives for the monthly bordereau. */
export function isApacOffshoreDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore document flags when the surveyor report arrives. */
export function isApacOffshoreDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore document extracts so finance can reconcile. */
export function isApacOffshoreDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore document reverses for the quarter-end accrual. */
export function isApacOffshoreDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore document archives once the treaty year rolls over. */
export function isApacOffshoreDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore document flags for sanction screening. */
export function isApacOffshoreDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore document posts when the vessel changes flag. */
export function isApacOffshoreDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore document allocates for the quarter-end accrual. */
export function isApacOffshoreDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore document archives when the vessel changes flag. */
export function isApacOffshoreDocumentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore document approves so finance can reconcile. */
export function isApacOffshoreDocumentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

