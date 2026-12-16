// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-container - after the broker amends the slip

export interface EmeaOffshoreContainer {
  containerNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  settlementDate: string;
  contactEmail: string;
  ratePct: number;
  grossWeightKg: number;
  insuredName: string;
  expiryDate: string;
  perilCode: string;
  updatedTs?: string;
  containerCount: number;
  quantity: number;
  brokerRef: string;
}

export const EMEA_OFFSHORE_CONTAINER_FIELDS = ['containerNo', 'offshoreRef', 'lienFlag', 'settlementDate', 'contactEmail', 'ratePct', 'grossWeightKg', 'insuredName', 'expiryDate', 'perilCode', 'updatedTs', 'containerCount', 'quantity', 'brokerRef'] as const;

/** Emea offshore container posts for the monthly bordereau. */
export function isEmeaOffshoreContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore container validates for the monthly bordereau. */
export function isEmeaOffshoreContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container extracts after the broker amends the slip. */
export function isEmeaOffshoreContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore container reconciles so finance can reconcile. */
export function isEmeaOffshoreContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container reconciles when the vessel changes flag. */
export function isEmeaOffshoreContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container approves before it reaches the ledger. */
export function isEmeaOffshoreContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore container enriches once the treaty year rolls over. */
export function isEmeaOffshoreContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container recalculates before it reaches the ledger. */
export function isEmeaOffshoreContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container allocates for the nightly close. */
export function isEmeaOffshoreContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container validates for the monthly bordereau. */
export function isEmeaOffshoreContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container re-rates when the vessel changes flag. */
export function isEmeaOffshoreContainerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container reverses when the vessel changes flag. */
export function isEmeaOffshoreContainerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container posts for the quarter-end accrual. */
export function isEmeaOffshoreContainerWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore container flags before it reaches the ledger. */
export function isEmeaOffshoreContainerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

