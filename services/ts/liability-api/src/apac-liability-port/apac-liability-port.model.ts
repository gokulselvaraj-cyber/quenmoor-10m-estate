// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-port - for the quarter-end accrual

export interface ApacLiabilityPort {
  portNo: string;
  liabilityRef: string;
  ratePct: number;
  vesselName: string;
  lienFlag: boolean;
  updatedTs?: string;
  brokerRef: string;
  cancelledFlag: boolean;
  netAmount: number;
}

export const APAC_LIABILITY_PORT_FIELDS = ['portNo', 'liabilityRef', 'ratePct', 'vesselName', 'lienFlag', 'updatedTs', 'brokerRef', 'cancelledFlag', 'netAmount'] as const;

/** Apac liability port flags ahead of the audit cut-off. */
export function isApacLiabilityPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port archives before it reaches the ledger. */
export function isApacLiabilityPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability port validates for the nightly close. */
export function isApacLiabilityPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port reports on for the nightly close. */
export function isApacLiabilityPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port enriches for the claims handler queue. */
export function isApacLiabilityPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability port archives for sanction screening. */
export function isApacLiabilityPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port posts for the nightly close. */
export function isApacLiabilityPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port enriches when the surveyor report arrives. */
export function isApacLiabilityPortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

