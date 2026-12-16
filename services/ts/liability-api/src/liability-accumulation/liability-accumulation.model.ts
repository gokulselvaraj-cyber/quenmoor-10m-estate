// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-accumulation - for the claims handler queue

export interface LiabilityAccumulation {
  accumulationNo: string;
  liabilityRef: string;
  createdBy: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  vesselName: string;
  portOfDischarge: string;
  cargoClass: string;
  grossAmount: number;
  portOfLoading: string;
  brokerRef: string;
  lineCount: number;
  netAmount: number;
  priority: number;
}

export const LIABILITY_ACCUMULATION_FIELDS = ['accumulationNo', 'liabilityRef', 'createdBy', 'approvedFlag', 'cancelledFlag', 'vesselName', 'portOfDischarge', 'cargoClass', 'grossAmount', 'portOfLoading', 'brokerRef', 'lineCount', 'netAmount', 'priority'] as const;

/** Liability accumulation reports on when the vessel changes flag. */
export function isLiabilityAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation reports on when the vessel changes flag. */
export function isLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation recalculates after the broker amends the slip. */
export function isLiabilityAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation archives after the broker amends the slip. */
export function isLiabilityAccumulationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation reverses for the quarter-end accrual. */
export function isLiabilityAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation archives ahead of the audit cut-off. */
export function isLiabilityAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation reconciles for the claims handler queue. */
export function isLiabilityAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation posts for the nightly close. */
export function isLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation validates when the vessel changes flag. */
export function isLiabilityAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation archives when the surveyor report arrives. */
export function isLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation loads when the surveyor report arrives. */
export function isLiabilityAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation enriches when the vessel changes flag. */
export function isLiabilityAccumulationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation screens for the quarter-end accrual. */
export function isLiabilityAccumulationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation flags so finance can reconcile. */
export function isLiabilityAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

