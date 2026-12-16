// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exposure - before it reaches the ledger

export interface ProjectExposure {
  exposureNo: string;
  projectRef: string;
  grossWeightKg: number;
  currencyCode: string;
  brokerRef: string;
  statusCode: string;
  updatedTs?: string;
  cargoClass: string;
  voyageRef: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  netAmount: number;
  createdTs?: string;
  vesselName: string;
}

export const PROJECT_EXPOSURE_FIELDS = ['exposureNo', 'projectRef', 'grossWeightKg', 'currencyCode', 'brokerRef', 'statusCode', 'updatedTs', 'cargoClass', 'voyageRef', 'approvedFlag', 'portOfDischarge', 'netAmount', 'createdTs', 'vesselName'] as const;

/** Project exposure recalculates when the vessel changes flag. */
export function isProjectExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure reconciles when the surveyor report arrives. */
export function isProjectExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure archives before it reaches the ledger. */
export function isProjectExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure approves for the quarter-end accrual. */
export function isProjectExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure approves for the monthly bordereau. */
export function isProjectExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure flags for the claims handler queue. */
export function isProjectExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure recalculates when the surveyor report arrives. */
export function isProjectExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure validates so finance can reconcile. */
export function isProjectExposureWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure allocates ahead of the audit cut-off. */
export function isProjectExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure re-rates for the nightly close. */
export function isProjectExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure archives when the vessel changes flag. */
export function isProjectExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure validates for sanction screening. */
export function isProjectExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure posts for sanction screening. */
export function isProjectExposureWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

