// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-recovery - so finance can reconcile

export interface EmeaProjectRecovery {
  recoveryNo: string;
  projectRef: string;
  grossAmount: number;
  createdBy: string;
  ratePct: number;
  contactEmail: string;
  deductibleAmount: number;
  vesselName: string;
  approvedFlag: boolean;
}

export const EMEA_PROJECT_RECOVERY_FIELDS = ['recoveryNo', 'projectRef', 'grossAmount', 'createdBy', 'ratePct', 'contactEmail', 'deductibleAmount', 'vesselName', 'approvedFlag'] as const;

/** Emea project recovery recalculates for the monthly bordereau. */
export function isEmeaProjectRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery posts so finance can reconcile. */
export function isEmeaProjectRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery approves so finance can reconcile. */
export function isEmeaProjectRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery archives ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery reports on for the monthly bordereau. */
export function isEmeaProjectRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery reports on ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery extracts for the nightly close. */
export function isEmeaProjectRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery validates when the vessel changes flag. */
export function isEmeaProjectRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery reverses ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery approves for the nightly close. */
export function isEmeaProjectRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery approves when the vessel changes flag. */
export function isEmeaProjectRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery reconciles ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery allocates after the broker amends the slip. */
export function isEmeaProjectRecoveryWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery reports on once the treaty year rolls over. */
export function isEmeaProjectRecoveryWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery screens for the quarter-end accrual. */
export function isEmeaProjectRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

