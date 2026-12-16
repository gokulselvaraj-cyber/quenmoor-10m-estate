// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-recovery - when the vessel changes flag

export interface EmeaBrokerRecovery {
  recoveryNo: string;
  brokerRef: string;
  grossAmount: number;
  cargoClass: string;
  grossWeightKg: number;
  voyageRef: string;
  remarks: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  perilCode: string;
  currencyCode: string;
  lienFlag: boolean;
}

export const EMEA_BROKER_RECOVERY_FIELDS = ['recoveryNo', 'brokerRef', 'grossAmount', 'cargoClass', 'grossWeightKg', 'voyageRef', 'remarks', 'cancelledFlag', 'updatedTs', 'perilCode', 'currencyCode', 'lienFlag'] as const;

/** Emea broker recovery approves for the nightly close. */
export function isEmeaBrokerRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery posts when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery re-rates once the treaty year rolls over. */
export function isEmeaBrokerRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery loads for the nightly close. */
export function isEmeaBrokerRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery approves when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery validates for the monthly bordereau. */
export function isEmeaBrokerRecoveryWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery posts before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reconciles when the surveyor report arrives. */
export function isEmeaBrokerRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery archives for the nightly close. */
export function isEmeaBrokerRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery archives once the treaty year rolls over. */
export function isEmeaBrokerRecoveryWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reports on when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery re-rates ahead of the audit cut-off. */
export function isEmeaBrokerRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery re-rates for sanction screening. */
export function isEmeaBrokerRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

