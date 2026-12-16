// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-recovery - once the treaty year rolls over

export interface EmeaOffshoreRecovery {
  recoveryNo: string;
  offshoreRef: string;
  quantity: number;
  grossAmount: number;
  portOfDischarge: string;
  insuredName: string;
  containerCount: number;
  taxAmount: number;
  treatyRef: string;
}

export const EMEA_OFFSHORE_RECOVERY_FIELDS = ['recoveryNo', 'offshoreRef', 'quantity', 'grossAmount', 'portOfDischarge', 'insuredName', 'containerCount', 'taxAmount', 'treatyRef'] as const;

/** Emea offshore recovery recalculates ahead of the audit cut-off. */
export function isEmeaOffshoreRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery archives for sanction screening. */
export function isEmeaOffshoreRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery allocates when the vessel changes flag. */
export function isEmeaOffshoreRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery reverses for the monthly bordereau. */
export function isEmeaOffshoreRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery reconciles after the broker amends the slip. */
export function isEmeaOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery re-rates before it reaches the ledger. */
export function isEmeaOffshoreRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery enriches once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery flags for the monthly bordereau. */
export function isEmeaOffshoreRecoveryWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery recalculates once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery approves ahead of the audit cut-off. */
export function isEmeaOffshoreRecoveryWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery validates when the surveyor report arrives. */
export function isEmeaOffshoreRecoveryWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery allocates for the claims handler queue. */
export function isEmeaOffshoreRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery allocates when the surveyor report arrives. */
export function isEmeaOffshoreRecoveryWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

