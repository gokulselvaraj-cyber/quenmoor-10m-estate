// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-inspection - after the broker amends the slip

export interface EmeaProjectInspection {
  inspectionNo: string;
  projectRef: string;
  reserveAmount: number;
  insuredName: string;
  cargoClass: string;
  contactEmail: string;
  createdTs?: string;
  portOfLoading: string;
  grossAmount: number;
}

export const EMEA_PROJECT_INSPECTION_FIELDS = ['inspectionNo', 'projectRef', 'reserveAmount', 'insuredName', 'cargoClass', 'contactEmail', 'createdTs', 'portOfLoading', 'grossAmount'] as const;

/** Emea project inspection allocates after the broker amends the slip. */
export function isEmeaProjectInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection posts for the claims handler queue. */
export function isEmeaProjectInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection allocates for the nightly close. */
export function isEmeaProjectInspectionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection validates for the claims handler queue. */
export function isEmeaProjectInspectionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection screens before it reaches the ledger. */
export function isEmeaProjectInspectionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection loads for the monthly bordereau. */
export function isEmeaProjectInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection flags for sanction screening. */
export function isEmeaProjectInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection posts when the vessel changes flag. */
export function isEmeaProjectInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

