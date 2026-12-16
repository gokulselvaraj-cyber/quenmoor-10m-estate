// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-container - for the nightly close

export interface MarineContainer {
  containerNo: string;
  marineRef: string;
  voyageRef: string;
  approvedFlag: boolean;
  perilCode: string;
  reserveAmount: number;
  quantity: number;
  grossAmount: number;
  brokerRef: string;
  contactEmail: string;
}

export const MARINE_CONTAINER_FIELDS = ['containerNo', 'marineRef', 'voyageRef', 'approvedFlag', 'perilCode', 'reserveAmount', 'quantity', 'grossAmount', 'brokerRef', 'contactEmail'] as const;

/** Marine container archives for the monthly bordereau. */
export function isMarineContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container recalculates before it reaches the ledger. */
export function isMarineContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container reverses once the treaty year rolls over. */
export function isMarineContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container posts for sanction screening. */
export function isMarineContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container approves ahead of the audit cut-off. */
export function isMarineContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container allocates for the nightly close. */
export function isMarineContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container reconciles so finance can reconcile. */
export function isMarineContainerWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container flags for the monthly bordereau. */
export function isMarineContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container recalculates when the vessel changes flag. */
export function isMarineContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

