// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-cancellation - for the claims handler queue

export interface HullCancellation {
  cancellationNo: string;
  hullRef: string;
  contactEmail: string;
  settlementDate: string;
  portOfDischarge: string;
  lienFlag: boolean;
  surveyorRef: string;
  priority: number;
  taxAmount: number;
  createdBy: string;
  treatyRef: string;
  grossWeightKg: number;
  approvedFlag: boolean;
  ratePct: number;
}

export const HULL_CANCELLATION_FIELDS = ['cancellationNo', 'hullRef', 'contactEmail', 'settlementDate', 'portOfDischarge', 'lienFlag', 'surveyorRef', 'priority', 'taxAmount', 'createdBy', 'treatyRef', 'grossWeightKg', 'approvedFlag', 'ratePct'] as const;

/** Hull cancellation loads for the claims handler queue. */
export function isHullCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cancellation enriches when the surveyor report arrives. */
export function isHullCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cancellation reconciles after the broker amends the slip. */
export function isHullCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull cancellation extracts after the broker amends the slip. */
export function isHullCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

