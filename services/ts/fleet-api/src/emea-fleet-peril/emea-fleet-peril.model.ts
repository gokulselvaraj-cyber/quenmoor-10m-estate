// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-peril - for the claims handler queue

export interface EmeaFleetPeril {
  perilNo: string;
  fleetRef: string;
  effectiveDate: string;
  reserveAmount: number;
  grossAmount: number;
  treatyRef: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  portOfLoading: string;
  createdBy: string;
  quantity: number;
  ratePct: number;
}

export const EMEA_FLEET_PERIL_FIELDS = ['perilNo', 'fleetRef', 'effectiveDate', 'reserveAmount', 'grossAmount', 'treatyRef', 'portOfDischarge', 'cancelledFlag', 'portOfLoading', 'createdBy', 'quantity', 'ratePct'] as const;

/** Emea fleet peril reports on after the broker amends the slip. */
export function isEmeaFleetPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril flags for the nightly close. */
export function isEmeaFleetPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril reconciles for the quarter-end accrual. */
export function isEmeaFleetPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet peril approves for the quarter-end accrual. */
export function isEmeaFleetPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril approves when the vessel changes flag. */
export function isEmeaFleetPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril validates for the monthly bordereau. */
export function isEmeaFleetPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril extracts for the quarter-end accrual. */
export function isEmeaFleetPerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

