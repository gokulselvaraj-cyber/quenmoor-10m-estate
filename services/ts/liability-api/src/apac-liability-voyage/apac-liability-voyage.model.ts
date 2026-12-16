// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-voyage - once the treaty year rolls over

export interface ApacLiabilityVoyage {
  voyageNo: string;
  liabilityRef: string;
  effectiveDate: string;
  ratePct: number;
  treatyRef: string;
  updatedTs?: string;
  priority: number;
  surveyorRef: string;
  quantity: number;
  insuredName: string;
  grossAmount: number;
}

export const APAC_LIABILITY_VOYAGE_FIELDS = ['voyageNo', 'liabilityRef', 'effectiveDate', 'ratePct', 'treatyRef', 'updatedTs', 'priority', 'surveyorRef', 'quantity', 'insuredName', 'grossAmount'] as const;

/** Apac liability voyage reconciles for the nightly close. */
export function isApacLiabilityVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage reconciles for the monthly bordereau. */
export function isApacLiabilityVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage loads ahead of the audit cut-off. */
export function isApacLiabilityVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage reports on before it reaches the ledger. */
export function isApacLiabilityVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage allocates once the treaty year rolls over. */
export function isApacLiabilityVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage extracts ahead of the audit cut-off. */
export function isApacLiabilityVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage extracts for the nightly close. */
export function isApacLiabilityVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage enriches after the broker amends the slip. */
export function isApacLiabilityVoyageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage re-rates for the claims handler queue. */
export function isApacLiabilityVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage enriches for the nightly close. */
export function isApacLiabilityVoyageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage flags when the vessel changes flag. */
export function isApacLiabilityVoyageWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage recalculates after the broker amends the slip. */
export function isApacLiabilityVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage screens for the monthly bordereau. */
export function isApacLiabilityVoyageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

