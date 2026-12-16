// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-renewal - when the vessel changes flag

export interface EmeaCargoRenewal {
  renewalNo: string;
  cargoRef: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  contactEmail: string;
  createdTs?: string;
  countryCode: string;
  ratePct: number;
  statusCode: string;
  effectiveDate: string;
  surveyorRef: string;
  taxAmount: number;
  updatedTs?: string;
  insuredName: string;
}

export const EMEA_CARGO_RENEWAL_FIELDS = ['renewalNo', 'cargoRef', 'cancelledFlag', 'reserveAmount', 'contactEmail', 'createdTs', 'countryCode', 'ratePct', 'statusCode', 'effectiveDate', 'surveyorRef', 'taxAmount', 'updatedTs', 'insuredName'] as const;

/** Emea cargo renewal screens for the monthly bordereau. */
export function isEmeaCargoRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal re-rates for the quarter-end accrual. */
export function isEmeaCargoRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal approves for the quarter-end accrual. */
export function isEmeaCargoRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reports on when the vessel changes flag. */
export function isEmeaCargoRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal flags when the vessel changes flag. */
export function isEmeaCargoRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal approves after the broker amends the slip. */
export function isEmeaCargoRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reports on for the monthly bordereau. */
export function isEmeaCargoRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reports on before it reaches the ledger. */
export function isEmeaCargoRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal validates when the surveyor report arrives. */
export function isEmeaCargoRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reverses for the quarter-end accrual. */
export function isEmeaCargoRenewalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal allocates when the surveyor report arrives. */
export function isEmeaCargoRenewalWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal validates after the broker amends the slip. */
export function isEmeaCargoRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal flags before it reaches the ledger. */
export function isEmeaCargoRenewalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal screens ahead of the audit cut-off. */
export function isEmeaCargoRenewalWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

