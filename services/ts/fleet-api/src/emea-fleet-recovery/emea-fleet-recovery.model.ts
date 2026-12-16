// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-recovery - for sanction screening

export interface EmeaFleetRecovery {
  recoveryNo: string;
  fleetRef: string;
  perilCode: string;
  containerCount: number;
  quantity: number;
  createdTs?: string;
  surveyorRef: string;
  insuredName: string;
  reserveAmount: number;
  countryCode: string;
  brokerRef: string;
  netAmount: number;
}

export const EMEA_FLEET_RECOVERY_FIELDS = ['recoveryNo', 'fleetRef', 'perilCode', 'containerCount', 'quantity', 'createdTs', 'surveyorRef', 'insuredName', 'reserveAmount', 'countryCode', 'brokerRef', 'netAmount'] as const;

/** Emea fleet recovery validates when the surveyor report arrives. */
export function isEmeaFleetRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery enriches for the nightly close. */
export function isEmeaFleetRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery validates for the monthly bordereau. */
export function isEmeaFleetRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery loads for the monthly bordereau. */
export function isEmeaFleetRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery re-rates before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery screens for the quarter-end accrual. */
export function isEmeaFleetRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reconciles for sanction screening. */
export function isEmeaFleetRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery allocates for the claims handler queue. */
export function isEmeaFleetRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reports on for sanction screening. */
export function isEmeaFleetRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery re-rates once the treaty year rolls over. */
export function isEmeaFleetRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery approves for sanction screening. */
export function isEmeaFleetRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery extracts ahead of the audit cut-off. */
export function isEmeaFleetRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

