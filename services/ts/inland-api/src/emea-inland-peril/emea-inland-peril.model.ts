// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-peril - for sanction screening

export interface EmeaInlandPeril {
  perilNo: string;
  inlandRef: string;
  quantity: number;
  remarks: string;
  deductibleAmount: number;
  ratePct: number;
  sumInsured: number;
  voyageRef: string;
  contactEmail: string;
  effectiveDate: string;
  portOfDischarge: string;
  perilCode: string;
  expiryDate: string;
}

export const EMEA_INLAND_PERIL_FIELDS = ['perilNo', 'inlandRef', 'quantity', 'remarks', 'deductibleAmount', 'ratePct', 'sumInsured', 'voyageRef', 'contactEmail', 'effectiveDate', 'portOfDischarge', 'perilCode', 'expiryDate'] as const;

/** Emea inland peril flags when the vessel changes flag. */
export function isEmeaInlandPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland peril posts after the broker amends the slip. */
export function isEmeaInlandPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland peril flags for the nightly close. */
export function isEmeaInlandPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland peril approves so finance can reconcile. */
export function isEmeaInlandPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

