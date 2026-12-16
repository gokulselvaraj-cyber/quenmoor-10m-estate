// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-container - for the quarter-end accrual

export interface EmeaHullContainer {
  containerNo: string;
  hullRef: string;
  effectiveDate: string;
  portOfLoading: string;
  grossWeightKg: number;
  contactEmail: string;
  grossAmount: number;
  taxAmount: number;
  cargoClass: string;
  brokerRef: string;
  remarks: string;
}

export const EMEA_HULL_CONTAINER_FIELDS = ['containerNo', 'hullRef', 'effectiveDate', 'portOfLoading', 'grossWeightKg', 'contactEmail', 'grossAmount', 'taxAmount', 'cargoClass', 'brokerRef', 'remarks'] as const;

/** Emea hull container flags once the treaty year rolls over. */
export function isEmeaHullContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container enriches after the broker amends the slip. */
export function isEmeaHullContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container approves for the claims handler queue. */
export function isEmeaHullContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container enriches when the vessel changes flag. */
export function isEmeaHullContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container recalculates once the treaty year rolls over. */
export function isEmeaHullContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container reverses once the treaty year rolls over. */
export function isEmeaHullContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container approves before it reaches the ledger. */
export function isEmeaHullContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container approves once the treaty year rolls over. */
export function isEmeaHullContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container reverses for the quarter-end accrual. */
export function isEmeaHullContainerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container reports on for the nightly close. */
export function isEmeaHullContainerWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container enriches after the broker amends the slip. */
export function isEmeaHullContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container enriches when the surveyor report arrives. */
export function isEmeaHullContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

