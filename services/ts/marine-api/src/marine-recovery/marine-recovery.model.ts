// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-recovery - once the treaty year rolls over

export interface MarineRecovery {
  recoveryNo: string;
  marineRef: string;
  remarks: string;
  brokerRef: string;
  netAmount: number;
  currencyCode: string;
  createdBy: string;
  voyageRef: string;
  containerCount: number;
  effectiveDate: string;
  portOfLoading: string;
  updatedTs?: string;
  settlementDate: string;
}

export const MARINE_RECOVERY_FIELDS = ['recoveryNo', 'marineRef', 'remarks', 'brokerRef', 'netAmount', 'currencyCode', 'createdBy', 'voyageRef', 'containerCount', 'effectiveDate', 'portOfLoading', 'updatedTs', 'settlementDate'] as const;

/** Marine recovery re-rates for the nightly close. */
export function isMarineRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery approves for sanction screening. */
export function isMarineRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery posts when the surveyor report arrives. */
export function isMarineRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery reconciles when the vessel changes flag. */
export function isMarineRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery allocates when the vessel changes flag. */
export function isMarineRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery allocates for sanction screening. */
export function isMarineRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine recovery allocates when the surveyor report arrives. */
export function isMarineRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery recalculates when the surveyor report arrives. */
export function isMarineRecoveryWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery loads for the monthly bordereau. */
export function isMarineRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery approves for the monthly bordereau. */
export function isMarineRecoveryWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery allocates for the claims handler queue. */
export function isMarineRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery recalculates after the broker amends the slip. */
export function isMarineRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

