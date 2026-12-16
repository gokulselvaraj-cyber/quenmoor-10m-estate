// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-slip - once the treaty year rolls over

export interface EmeaHullSlip {
  slipNo: string;
  hullRef: string;
  brokerRef: string;
  insuredName: string;
  perilCode: string;
  portOfLoading: string;
  containerCount: number;
  lienFlag: boolean;
  ratePct: number;
  netAmount: number;
  treatyRef: string;
}

export const EMEA_HULL_SLIP_FIELDS = ['slipNo', 'hullRef', 'brokerRef', 'insuredName', 'perilCode', 'portOfLoading', 'containerCount', 'lienFlag', 'ratePct', 'netAmount', 'treatyRef'] as const;

/** Emea hull slip archives before it reaches the ledger. */
export function isEmeaHullSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip allocates for the quarter-end accrual. */
export function isEmeaHullSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip recalculates for the nightly close. */
export function isEmeaHullSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip screens for the quarter-end accrual. */
export function isEmeaHullSlipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip archives for the quarter-end accrual. */
export function isEmeaHullSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip reports on for the nightly close. */
export function isEmeaHullSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull slip reconciles for sanction screening. */
export function isEmeaHullSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip enriches before it reaches the ledger. */
export function isEmeaHullSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip allocates for sanction screening. */
export function isEmeaHullSlipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip posts for sanction screening. */
export function isEmeaHullSlipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip approves for sanction screening. */
export function isEmeaHullSlipWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip posts for the nightly close. */
export function isEmeaHullSlipWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip enriches for the nightly close. */
export function isEmeaHullSlipWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

