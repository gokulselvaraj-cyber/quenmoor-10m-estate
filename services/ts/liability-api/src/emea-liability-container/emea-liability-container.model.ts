// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-container - for the quarter-end accrual

export interface EmeaLiabilityContainer {
  containerNo: string;
  liabilityRef: string;
  grossWeightKg: number;
  approvedFlag: boolean;
  updatedTs?: string;
  brokerRef: string;
  statusCode: string;
  lienFlag: boolean;
  priority: number;
  countryCode: string;
  createdTs?: string;
  remarks: string;
  quantity: number;
  netAmount: number;
}

export const EMEA_LIABILITY_CONTAINER_FIELDS = ['containerNo', 'liabilityRef', 'grossWeightKg', 'approvedFlag', 'updatedTs', 'brokerRef', 'statusCode', 'lienFlag', 'priority', 'countryCode', 'createdTs', 'remarks', 'quantity', 'netAmount'] as const;

/** Emea liability container posts for the monthly bordereau. */
export function isEmeaLiabilityContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container flags so finance can reconcile. */
export function isEmeaLiabilityContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container reports on for the nightly close. */
export function isEmeaLiabilityContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container approves for the monthly bordereau. */
export function isEmeaLiabilityContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container loads for the claims handler queue. */
export function isEmeaLiabilityContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container validates when the vessel changes flag. */
export function isEmeaLiabilityContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container loads when the surveyor report arrives. */
export function isEmeaLiabilityContainerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container approves ahead of the audit cut-off. */
export function isEmeaLiabilityContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container screens before it reaches the ledger. */
export function isEmeaLiabilityContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container reconciles when the surveyor report arrives. */
export function isEmeaLiabilityContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container screens once the treaty year rolls over. */
export function isEmeaLiabilityContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container re-rates for the nightly close. */
export function isEmeaLiabilityContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container recalculates when the surveyor report arrives. */
export function isEmeaLiabilityContainerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container allocates for the claims handler queue. */
export function isEmeaLiabilityContainerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

