// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-hold - after the broker amends the slip

export interface EmeaOffshoreHold {
  holdNo: string;
  offshoreRef: string;
  perilCode: string;
  insuredName: string;
  ratePct: number;
  statusCode: string;
  brokerRef: string;
  effectiveDate: string;
  contactEmail: string;
  portOfLoading: string;
}

export const EMEA_OFFSHORE_HOLD_FIELDS = ['holdNo', 'offshoreRef', 'perilCode', 'insuredName', 'ratePct', 'statusCode', 'brokerRef', 'effectiveDate', 'contactEmail', 'portOfLoading'] as const;

/** Emea offshore hold posts once the treaty year rolls over. */
export function isEmeaOffshoreHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reports on for the quarter-end accrual. */
export function isEmeaOffshoreHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold flags for the claims handler queue. */
export function isEmeaOffshoreHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore hold screens before it reaches the ledger. */
export function isEmeaOffshoreHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold flags for the nightly close. */
export function isEmeaOffshoreHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reports on once the treaty year rolls over. */
export function isEmeaOffshoreHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold enriches for sanction screening. */
export function isEmeaOffshoreHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold extracts so finance can reconcile. */
export function isEmeaOffshoreHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold enriches for sanction screening. */
export function isEmeaOffshoreHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold approves for the monthly bordereau. */
export function isEmeaOffshoreHoldWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reverses for the monthly bordereau. */
export function isEmeaOffshoreHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore hold enriches after the broker amends the slip. */
export function isEmeaOffshoreHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

