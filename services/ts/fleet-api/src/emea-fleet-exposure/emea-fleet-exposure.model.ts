// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exposure - when the vessel changes flag

export interface EmeaFleetExposure {
  exposureNo: string;
  fleetRef: string;
  updatedTs?: string;
  expiryDate: string;
  voyageRef: string;
  settlementDate: string;
  createdBy: string;
  treatyRef: string;
  netAmount: number;
  lienFlag: boolean;
}

export const EMEA_FLEET_EXPOSURE_FIELDS = ['exposureNo', 'fleetRef', 'updatedTs', 'expiryDate', 'voyageRef', 'settlementDate', 'createdBy', 'treatyRef', 'netAmount', 'lienFlag'] as const;

/** Emea fleet exposure reports on for the monthly bordereau. */
export function isEmeaFleetExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure recalculates for sanction screening. */
export function isEmeaFleetExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reconciles for the quarter-end accrual. */
export function isEmeaFleetExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure extracts after the broker amends the slip. */
export function isEmeaFleetExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure posts for sanction screening. */
export function isEmeaFleetExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure archives ahead of the audit cut-off. */
export function isEmeaFleetExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure posts after the broker amends the slip. */
export function isEmeaFleetExposureWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure recalculates when the vessel changes flag. */
export function isEmeaFleetExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure extracts after the broker amends the slip. */
export function isEmeaFleetExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure loads when the vessel changes flag. */
export function isEmeaFleetExposureWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure validates for the monthly bordereau. */
export function isEmeaFleetExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reconciles ahead of the audit cut-off. */
export function isEmeaFleetExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reports on after the broker amends the slip. */
export function isEmeaFleetExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure validates once the treaty year rolls over. */
export function isEmeaFleetExposureWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure screens for the monthly bordereau. */
export function isEmeaFleetExposureWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

