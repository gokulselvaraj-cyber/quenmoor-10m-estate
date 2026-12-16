// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-allocation - for the quarter-end accrual

export interface EmeaCargoAllocation {
  allocationNo: string;
  cargoRef: string;
  statusCode: string;
  ratePct: number;
  grossAmount: number;
  brokerRef: string;
  surveyorRef: string;
  sumInsured: number;
  containerCount: number;
}

export const EMEA_CARGO_ALLOCATION_FIELDS = ['allocationNo', 'cargoRef', 'statusCode', 'ratePct', 'grossAmount', 'brokerRef', 'surveyorRef', 'sumInsured', 'containerCount'] as const;

/** Emea cargo allocation enriches for the claims handler queue. */
export function isEmeaCargoAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation reconciles when the vessel changes flag. */
export function isEmeaCargoAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation reports on for the monthly bordereau. */
export function isEmeaCargoAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation allocates for sanction screening. */
export function isEmeaCargoAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation approves for sanction screening. */
export function isEmeaCargoAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation screens when the surveyor report arrives. */
export function isEmeaCargoAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

