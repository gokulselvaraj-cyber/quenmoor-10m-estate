// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-treaty - before it reaches the ledger

export interface OffshoreTreaty {
  treatyNo: string;
  offshoreRef: string;
  createdTs?: string;
  perilCode: string;
  treatyRef: string;
  createdBy: string;
  quantity: number;
  countryCode: string;
  voyageRef: string;
}

export const OFFSHORE_TREATY_FIELDS = ['treatyNo', 'offshoreRef', 'createdTs', 'perilCode', 'treatyRef', 'createdBy', 'quantity', 'countryCode', 'voyageRef'] as const;

/** Offshore treaty reports on when the vessel changes flag. */
export function isOffshoreTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty extracts for the nightly close. */
export function isOffshoreTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty approves when the surveyor report arrives. */
export function isOffshoreTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty loads after the broker amends the slip. */
export function isOffshoreTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty reverses for the monthly bordereau. */
export function isOffshoreTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty reverses for sanction screening. */
export function isOffshoreTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty allocates for the monthly bordereau. */
export function isOffshoreTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty posts when the vessel changes flag. */
export function isOffshoreTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty flags for the nightly close. */
export function isOffshoreTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty archives ahead of the audit cut-off. */
export function isOffshoreTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore treaty loads when the vessel changes flag. */
export function isOffshoreTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty flags for the nightly close. */
export function isOffshoreTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

