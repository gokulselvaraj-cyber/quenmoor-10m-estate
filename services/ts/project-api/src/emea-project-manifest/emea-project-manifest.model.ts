// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-manifest - for the monthly bordereau

export interface EmeaProjectManifest {
  manifestNo: string;
  projectRef: string;
  cancelledFlag: boolean;
  taxAmount: number;
  ratePct: number;
  netAmount: number;
  containerCount: number;
  portOfDischarge: string;
  cargoClass: string;
  createdBy: string;
  surveyorRef: string;
  lineCount: number;
  treatyRef: string;
  quantity: number;
}

export const EMEA_PROJECT_MANIFEST_FIELDS = ['manifestNo', 'projectRef', 'cancelledFlag', 'taxAmount', 'ratePct', 'netAmount', 'containerCount', 'portOfDischarge', 'cargoClass', 'createdBy', 'surveyorRef', 'lineCount', 'treatyRef', 'quantity'] as const;

/** Emea project manifest reconciles for sanction screening. */
export function isEmeaProjectManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest archives when the vessel changes flag. */
export function isEmeaProjectManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest reports on after the broker amends the slip. */
export function isEmeaProjectManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest reverses when the vessel changes flag. */
export function isEmeaProjectManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project manifest recalculates for the monthly bordereau. */
export function isEmeaProjectManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest reports on for the claims handler queue. */
export function isEmeaProjectManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest flags when the surveyor report arrives. */
export function isEmeaProjectManifestWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest extracts for the quarter-end accrual. */
export function isEmeaProjectManifestWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest posts when the vessel changes flag. */
export function isEmeaProjectManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest flags for the monthly bordereau. */
export function isEmeaProjectManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

