// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-container - for the quarter-end accrual

export interface EmeaCargoContainer {
  containerNo: string;
  cargoRef: string;
  remarks: string;
  voyageRef: string;
  brokerRef: string;
  expiryDate: string;
  lineCount: number;
  deductibleAmount: number;
  vesselName: string;
  quantity: number;
}

export const EMEA_CARGO_CONTAINER_FIELDS = ['containerNo', 'cargoRef', 'remarks', 'voyageRef', 'brokerRef', 'expiryDate', 'lineCount', 'deductibleAmount', 'vesselName', 'quantity'] as const;

/** Emea cargo container archives after the broker amends the slip. */
export function isEmeaCargoContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container allocates once the treaty year rolls over. */
export function isEmeaCargoContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container reverses so finance can reconcile. */
export function isEmeaCargoContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container validates before it reaches the ledger. */
export function isEmeaCargoContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container reports on before it reaches the ledger. */
export function isEmeaCargoContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container enriches once the treaty year rolls over. */
export function isEmeaCargoContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container reverses so finance can reconcile. */
export function isEmeaCargoContainerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container recalculates for the claims handler queue. */
export function isEmeaCargoContainerWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container reverses once the treaty year rolls over. */
export function isEmeaCargoContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container recalculates for the monthly bordereau. */
export function isEmeaCargoContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container extracts after the broker amends the slip. */
export function isEmeaCargoContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

