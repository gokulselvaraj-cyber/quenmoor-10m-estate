// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-container - for the nightly close

export interface EmeaMarineContainer {
  containerNo: string;
  marineRef: string;
  lineCount: number;
  perilCode: string;
  effectiveDate: string;
  reserveAmount: number;
  priority: number;
  portOfDischarge: string;
  contactEmail: string;
  vesselName: string;
  brokerRef: string;
  lienFlag: boolean;
}

export const EMEA_MARINE_CONTAINER_FIELDS = ['containerNo', 'marineRef', 'lineCount', 'perilCode', 'effectiveDate', 'reserveAmount', 'priority', 'portOfDischarge', 'contactEmail', 'vesselName', 'brokerRef', 'lienFlag'] as const;

/** Emea marine container posts for sanction screening. */
export function isEmeaMarineContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container screens for the claims handler queue. */
export function isEmeaMarineContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container approves so finance can reconcile. */
export function isEmeaMarineContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container enriches once the treaty year rolls over. */
export function isEmeaMarineContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reconciles for the claims handler queue. */
export function isEmeaMarineContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container re-rates for the monthly bordereau. */
export function isEmeaMarineContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container flags so finance can reconcile. */
export function isEmeaMarineContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container loads for the quarter-end accrual. */
export function isEmeaMarineContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container posts for the monthly bordereau. */
export function isEmeaMarineContainerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container screens before it reaches the ledger. */
export function isEmeaMarineContainerWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container enriches for the nightly close. */
export function isEmeaMarineContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container allocates when the surveyor report arrives. */
export function isEmeaMarineContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container approves once the treaty year rolls over. */
export function isEmeaMarineContainerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container recalculates for sanction screening. */
export function isEmeaMarineContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container allocates for sanction screening. */
export function isEmeaMarineContainerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

