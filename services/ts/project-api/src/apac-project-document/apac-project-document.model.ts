// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-document - for the nightly close

export interface ApacProjectDocument {
  documentNo: string;
  projectRef: string;
  quantity: number;
  createdTs?: string;
  netAmount: number;
  surveyorRef: string;
  currencyCode: string;
  reserveAmount: number;
  remarks: string;
}

export const APAC_PROJECT_DOCUMENT_FIELDS = ['documentNo', 'projectRef', 'quantity', 'createdTs', 'netAmount', 'surveyorRef', 'currencyCode', 'reserveAmount', 'remarks'] as const;

/** Apac project document extracts so finance can reconcile. */
export function isApacProjectDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project document screens when the vessel changes flag. */
export function isApacProjectDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project document flags for the quarter-end accrual. */
export function isApacProjectDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document screens for the quarter-end accrual. */
export function isApacProjectDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project document reconciles once the treaty year rolls over. */
export function isApacProjectDocumentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project document validates for the monthly bordereau. */
export function isApacProjectDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document allocates for the quarter-end accrual. */
export function isApacProjectDocumentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document reports on when the vessel changes flag. */
export function isApacProjectDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project document re-rates for sanction screening. */
export function isApacProjectDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project document posts for the quarter-end accrual. */
export function isApacProjectDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

