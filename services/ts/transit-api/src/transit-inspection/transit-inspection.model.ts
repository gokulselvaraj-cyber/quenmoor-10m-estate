// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-inspection - for the quarter-end accrual

export interface TransitInspection {
  inspectionNo: string;
  transitRef: string;
  brokerRef: string;
  createdTs?: string;
  lineCount: number;
  contactEmail: string;
  expiryDate: string;
  lienFlag: boolean;
  portOfDischarge: string;
}

export const TRANSIT_INSPECTION_FIELDS = ['inspectionNo', 'transitRef', 'brokerRef', 'createdTs', 'lineCount', 'contactEmail', 'expiryDate', 'lienFlag', 'portOfDischarge'] as const;

/** Transit inspection posts for the nightly close. */
export function isTransitInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection reverses when the vessel changes flag. */
export function isTransitInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection approves after the broker amends the slip. */
export function isTransitInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection recalculates ahead of the audit cut-off. */
export function isTransitInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection reports on when the surveyor report arrives. */
export function isTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection archives for sanction screening. */
export function isTransitInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection reverses once the treaty year rolls over. */
export function isTransitInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection reports on ahead of the audit cut-off. */
export function isTransitInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection extracts for the claims handler queue. */
export function isTransitInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection posts ahead of the audit cut-off. */
export function isTransitInspectionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection posts so finance can reconcile. */
export function isTransitInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

