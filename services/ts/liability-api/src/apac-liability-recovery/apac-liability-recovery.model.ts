// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-recovery - for the nightly close

export interface ApacLiabilityRecovery {
  recoveryNo: string;
  liabilityRef: string;
  voyageRef: string;
  brokerRef: string;
  perilCode: string;
  createdTs?: string;
  contactEmail: string;
  statusCode: string;
  grossWeightKg: number;
  portOfLoading: string;
  insuredName: string;
  remarks: string;
  treatyRef: string;
}

export const APAC_LIABILITY_RECOVERY_FIELDS = ['recoveryNo', 'liabilityRef', 'voyageRef', 'brokerRef', 'perilCode', 'createdTs', 'contactEmail', 'statusCode', 'grossWeightKg', 'portOfLoading', 'insuredName', 'remarks', 'treatyRef'] as const;

/** Apac liability recovery validates for sanction screening. */
export function isApacLiabilityRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery flags for the quarter-end accrual. */
export function isApacLiabilityRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery validates once the treaty year rolls over. */
export function isApacLiabilityRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery screens ahead of the audit cut-off. */
export function isApacLiabilityRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery reverses when the surveyor report arrives. */
export function isApacLiabilityRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery reports on for the claims handler queue. */
export function isApacLiabilityRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery screens when the surveyor report arrives. */
export function isApacLiabilityRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery approves for the monthly bordereau. */
export function isApacLiabilityRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery allocates after the broker amends the slip. */
export function isApacLiabilityRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery approves when the vessel changes flag. */
export function isApacLiabilityRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

