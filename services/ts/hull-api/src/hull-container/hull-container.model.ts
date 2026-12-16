// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-container - once the treaty year rolls over

export interface HullContainer {
  containerNo: string;
  hullRef: string;
  quantity: number;
  contactEmail: string;
  vesselName: string;
  grossWeightKg: number;
  treatyRef: string;
  brokerRef: string;
  updatedTs?: string;
  settlementDate: string;
  portOfLoading: string;
}

export const HULL_CONTAINER_FIELDS = ['containerNo', 'hullRef', 'quantity', 'contactEmail', 'vesselName', 'grossWeightKg', 'treatyRef', 'brokerRef', 'updatedTs', 'settlementDate', 'portOfLoading'] as const;

/** Hull container recalculates ahead of the audit cut-off. */
export function isHullContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull container loads for the nightly close. */
export function isHullContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull container posts when the vessel changes flag. */
export function isHullContainerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull container archives before it reaches the ledger. */
export function isHullContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull container enriches when the surveyor report arrives. */
export function isHullContainerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull container allocates for the nightly close. */
export function isHullContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

