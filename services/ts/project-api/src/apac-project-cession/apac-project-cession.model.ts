// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-cession - for sanction screening

export interface ApacProjectCession {
  cessionNo: string;
  projectRef: string;
  quantity: number;
  perilCode: string;
  currencyCode: string;
  vesselName: string;
  deductibleAmount: number;
  surveyorRef: string;
  countryCode: string;
  createdTs?: string;
  netAmount: number;
  remarks: string;
  statusCode: string;
}

export const APAC_PROJECT_CESSION_FIELDS = ['cessionNo', 'projectRef', 'quantity', 'perilCode', 'currencyCode', 'vesselName', 'deductibleAmount', 'surveyorRef', 'countryCode', 'createdTs', 'netAmount', 'remarks', 'statusCode'] as const;

/** Apac project cession flags once the treaty year rolls over. */
export function isApacProjectCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession reports on when the surveyor report arrives. */
export function isApacProjectCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cession validates so finance can reconcile. */
export function isApacProjectCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cession reverses once the treaty year rolls over. */
export function isApacProjectCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cession enriches before it reaches the ledger. */
export function isApacProjectCessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession allocates when the vessel changes flag. */
export function isApacProjectCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cession enriches for the claims handler queue. */
export function isApacProjectCessionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession enriches so finance can reconcile. */
export function isApacProjectCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cession extracts ahead of the audit cut-off. */
export function isApacProjectCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession reports on when the vessel changes flag. */
export function isApacProjectCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession recalculates ahead of the audit cut-off. */
export function isApacProjectCessionWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cession extracts for the nightly close. */
export function isApacProjectCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

