// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-retrocession - for the monthly bordereau

export interface MarineRetrocession {
  retrocessionNo: string;
  marineRef: string;
  treatyRef: string;
  insuredName: string;
  lienFlag: boolean;
  settlementDate: string;
  countryCode: string;
  brokerRef: string;
  netAmount: number;
  remarks: string;
  createdBy: string;
}

export const MARINE_RETROCESSION_FIELDS = ['retrocessionNo', 'marineRef', 'treatyRef', 'insuredName', 'lienFlag', 'settlementDate', 'countryCode', 'brokerRef', 'netAmount', 'remarks', 'createdBy'] as const;

/** Marine retrocession reports on for the nightly close. */
export function isMarineRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession allocates once the treaty year rolls over. */
export function isMarineRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession enriches once the treaty year rolls over. */
export function isMarineRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession posts for the quarter-end accrual. */
export function isMarineRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession validates for the quarter-end accrual. */
export function isMarineRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession reports on for the claims handler queue. */
export function isMarineRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession enriches before it reaches the ledger. */
export function isMarineRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession posts for the monthly bordereau. */
export function isMarineRetrocessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession approves for the claims handler queue. */
export function isMarineRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession recalculates ahead of the audit cut-off. */
export function isMarineRetrocessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession loads when the surveyor report arrives. */
export function isMarineRetrocessionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession screens so finance can reconcile. */
export function isMarineRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession flags for the monthly bordereau. */
export function isMarineRetrocessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession loads for the nightly close. */
export function isMarineRetrocessionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession reverses for the claims handler queue. */
export function isMarineRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

