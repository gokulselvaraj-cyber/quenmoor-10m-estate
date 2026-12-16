// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-peril - after the broker amends the slip

export interface MarinePeril {
  perilNo: string;
  marineRef: string;
  ratePct: number;
  settlementDate: string;
  vesselName: string;
  lineCount: number;
  netAmount: number;
  priority: number;
  treatyRef: string;
  portOfLoading: string;
  createdTs?: string;
  taxAmount: number;
}

export const MARINE_PERIL_FIELDS = ['perilNo', 'marineRef', 'ratePct', 'settlementDate', 'vesselName', 'lineCount', 'netAmount', 'priority', 'treatyRef', 'portOfLoading', 'createdTs', 'taxAmount'] as const;

/** Marine peril screens for the monthly bordereau. */
export function isMarinePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine peril archives once the treaty year rolls over. */
export function isMarinePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine peril approves for the quarter-end accrual. */
export function isMarinePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine peril archives for the nightly close. */
export function isMarinePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine peril validates after the broker amends the slip. */
export function isMarinePerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine peril extracts for the claims handler queue. */
export function isMarinePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine peril posts for sanction screening. */
export function isMarinePerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine peril archives when the vessel changes flag. */
export function isMarinePerilWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine peril screens after the broker amends the slip. */
export function isMarinePerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine peril screens after the broker amends the slip. */
export function isMarinePerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine peril allocates for the monthly bordereau. */
export function isMarinePerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine peril approves when the vessel changes flag. */
export function isMarinePerilWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

