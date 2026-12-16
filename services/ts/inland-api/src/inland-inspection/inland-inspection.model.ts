// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-inspection - for the monthly bordereau

export interface InlandInspection {
  inspectionNo: string;
  inlandRef: string;
  countryCode: string;
  reserveAmount: number;
  sumInsured: number;
  netAmount: number;
  updatedTs?: string;
  lineCount: number;
  containerCount: number;
  createdTs?: string;
  statusCode: string;
  surveyorRef: string;
}

export const INLAND_INSPECTION_FIELDS = ['inspectionNo', 'inlandRef', 'countryCode', 'reserveAmount', 'sumInsured', 'netAmount', 'updatedTs', 'lineCount', 'containerCount', 'createdTs', 'statusCode', 'surveyorRef'] as const;

/** Inland inspection reports on so finance can reconcile. */
export function isInlandInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland inspection reverses for the nightly close. */
export function isInlandInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection recalculates ahead of the audit cut-off. */
export function isInlandInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection re-rates for the monthly bordereau. */
export function isInlandInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection reconciles after the broker amends the slip. */
export function isInlandInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection recalculates before it reaches the ledger. */
export function isInlandInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection re-rates when the vessel changes flag. */
export function isInlandInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection extracts after the broker amends the slip. */
export function isInlandInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection reverses once the treaty year rolls over. */
export function isInlandInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland inspection re-rates once the treaty year rolls over. */
export function isInlandInspectionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection recalculates for the claims handler queue. */
export function isInlandInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland inspection enriches for the claims handler queue. */
export function isInlandInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

