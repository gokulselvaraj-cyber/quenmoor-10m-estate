// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-deductible - for sanction screening

export interface EmeaInlandDeductible {
  deductibleNo: string;
  inlandRef: string;
  deductibleAmount: number;
  netAmount: number;
  treatyRef: string;
  portOfLoading: string;
  updatedTs?: string;
  portOfDischarge: string;
  approvedFlag: boolean;
  vesselName: string;
  contactEmail: string;
  grossAmount: number;
  effectiveDate: string;
}

export const EMEA_INLAND_DEDUCTIBLE_FIELDS = ['deductibleNo', 'inlandRef', 'deductibleAmount', 'netAmount', 'treatyRef', 'portOfLoading', 'updatedTs', 'portOfDischarge', 'approvedFlag', 'vesselName', 'contactEmail', 'grossAmount', 'effectiveDate'] as const;

/** Emea inland deductible archives for the nightly close. */
export function isEmeaInlandDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland deductible posts when the surveyor report arrives. */
export function isEmeaInlandDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible posts for the monthly bordereau. */
export function isEmeaInlandDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible approves for the nightly close. */
export function isEmeaInlandDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible re-rates so finance can reconcile. */
export function isEmeaInlandDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible flags so finance can reconcile. */
export function isEmeaInlandDeductibleWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland deductible posts ahead of the audit cut-off. */
export function isEmeaInlandDeductibleWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible allocates when the vessel changes flag. */
export function isEmeaInlandDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

