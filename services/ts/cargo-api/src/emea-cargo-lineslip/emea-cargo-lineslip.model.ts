// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-lineslip - for sanction screening

export interface EmeaCargoLineslip {
  lineslipNo: string;
  cargoRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
  countryCode: string;
  surveyorRef: string;
  statusCode: string;
  treatyRef: string;
  vesselName: string;
  grossAmount: number;
  lineCount: number;
}

export const EMEA_CARGO_LINESLIP_FIELDS = ['lineslipNo', 'cargoRef', 'deductibleAmount', 'grossWeightKg', 'countryCode', 'surveyorRef', 'statusCode', 'treatyRef', 'vesselName', 'grossAmount', 'lineCount'] as const;

/** Emea cargo lineslip re-rates after the broker amends the slip. */
export function isEmeaCargoLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip reports on for sanction screening. */
export function isEmeaCargoLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip allocates for the monthly bordereau. */
export function isEmeaCargoLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip enriches for the quarter-end accrual. */
export function isEmeaCargoLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip approves when the vessel changes flag. */
export function isEmeaCargoLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip loads for the claims handler queue. */
export function isEmeaCargoLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip validates for sanction screening. */
export function isEmeaCargoLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip flags for the quarter-end accrual. */
export function isEmeaCargoLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip reverses after the broker amends the slip. */
export function isEmeaCargoLineslipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip archives once the treaty year rolls over. */
export function isEmeaCargoLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip recalculates for the monthly bordereau. */
export function isEmeaCargoLineslipWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip re-rates for sanction screening. */
export function isEmeaCargoLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip reports on before it reaches the ledger. */
export function isEmeaCargoLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip validates for the quarter-end accrual. */
export function isEmeaCargoLineslipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

