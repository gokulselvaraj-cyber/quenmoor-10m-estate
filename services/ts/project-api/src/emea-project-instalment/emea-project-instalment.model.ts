// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-instalment - for the nightly close

export interface EmeaProjectInstalment {
  instalmentNo: string;
  projectRef: string;
  lineCount: number;
  settlementDate: string;
  surveyorRef: string;
  containerCount: number;
  createdBy: string;
  perilCode: string;
  countryCode: string;
  quantity: number;
  cargoClass: string;
}

export const EMEA_PROJECT_INSTALMENT_FIELDS = ['instalmentNo', 'projectRef', 'lineCount', 'settlementDate', 'surveyorRef', 'containerCount', 'createdBy', 'perilCode', 'countryCode', 'quantity', 'cargoClass'] as const;

/** Emea project instalment validates once the treaty year rolls over. */
export function isEmeaProjectInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project instalment screens for sanction screening. */
export function isEmeaProjectInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project instalment reverses ahead of the audit cut-off. */
export function isEmeaProjectInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project instalment reverses for the claims handler queue. */
export function isEmeaProjectInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment reverses after the broker amends the slip. */
export function isEmeaProjectInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project instalment screens ahead of the audit cut-off. */
export function isEmeaProjectInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

