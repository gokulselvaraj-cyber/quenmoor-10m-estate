// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-recovery - for the nightly close

export interface EmeaCargoRecovery {
  recoveryNo: string;
  cargoRef: string;
  createdBy: string;
  netAmount: number;
  currencyCode: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
  statusCode: string;
  expiryDate: string;
  sumInsured: number;
  quantity: number;
  voyageRef: string;
}

export const EMEA_CARGO_RECOVERY_FIELDS = ['recoveryNo', 'cargoRef', 'createdBy', 'netAmount', 'currencyCode', 'lienFlag', 'cancelledFlag', 'statusCode', 'expiryDate', 'sumInsured', 'quantity', 'voyageRef'] as const;

/** Emea cargo recovery approves for sanction screening. */
export function isEmeaCargoRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery approves once the treaty year rolls over. */
export function isEmeaCargoRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery archives for sanction screening. */
export function isEmeaCargoRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery reconciles for the nightly close. */
export function isEmeaCargoRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery validates for sanction screening. */
export function isEmeaCargoRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery re-rates for the quarter-end accrual. */
export function isEmeaCargoRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery validates for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery archives after the broker amends the slip. */
export function isEmeaCargoRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery archives for the quarter-end accrual. */
export function isEmeaCargoRecoveryWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery flags when the vessel changes flag. */
export function isEmeaCargoRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery reverses once the treaty year rolls over. */
export function isEmeaCargoRecoveryWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery archives when the surveyor report arrives. */
export function isEmeaCargoRecoveryWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery allocates when the surveyor report arrives. */
export function isEmeaCargoRecoveryWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery extracts for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

