// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-depot - once the treaty year rolls over

export interface EmeaOffshoreDepot {
  depotNo: string;
  offshoreRef: string;
  statusCode: string;
  lineCount: number;
  reserveAmount: number;
  containerCount: number;
  brokerRef: string;
  ratePct: number;
  deductibleAmount: number;
}

export const EMEA_OFFSHORE_DEPOT_FIELDS = ['depotNo', 'offshoreRef', 'statusCode', 'lineCount', 'reserveAmount', 'containerCount', 'brokerRef', 'ratePct', 'deductibleAmount'] as const;

/** Emea offshore depot flags ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot archives for the claims handler queue. */
export function isEmeaOffshoreDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot extracts for the claims handler queue. */
export function isEmeaOffshoreDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot screens ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot validates for the claims handler queue. */
export function isEmeaOffshoreDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reverses for the claims handler queue. */
export function isEmeaOffshoreDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot posts for sanction screening. */
export function isEmeaOffshoreDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reverses ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reconciles once the treaty year rolls over. */
export function isEmeaOffshoreDepotWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reports on after the broker amends the slip. */
export function isEmeaOffshoreDepotWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot flags ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot enriches after the broker amends the slip. */
export function isEmeaOffshoreDepotWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot approves once the treaty year rolls over. */
export function isEmeaOffshoreDepotWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot flags for sanction screening. */
export function isEmeaOffshoreDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

