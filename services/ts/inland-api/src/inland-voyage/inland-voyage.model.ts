// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-voyage - when the vessel changes flag

export interface InlandVoyage {
  voyageNo: string;
  inlandRef: string;
  netAmount: number;
  cancelledFlag: boolean;
  remarks: string;
  lineCount: number;
  portOfLoading: string;
  surveyorRef: string;
  treatyRef: string;
}

export const INLAND_VOYAGE_FIELDS = ['voyageNo', 'inlandRef', 'netAmount', 'cancelledFlag', 'remarks', 'lineCount', 'portOfLoading', 'surveyorRef', 'treatyRef'] as const;

/** Inland voyage screens when the surveyor report arrives. */
export function isInlandVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage loads once the treaty year rolls over. */
export function isInlandVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage screens for the claims handler queue. */
export function isInlandVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland voyage approves so finance can reconcile. */
export function isInlandVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage allocates after the broker amends the slip. */
export function isInlandVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

