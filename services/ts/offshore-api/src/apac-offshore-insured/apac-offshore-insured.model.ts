// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-insured - for the nightly close

export interface ApacOffshoreInsured {
  insuredNo: string;
  offshoreRef: string;
  approvedFlag: boolean;
  lienFlag: boolean;
  effectiveDate: string;
  surveyorRef: string;
  portOfLoading: string;
  taxAmount: number;
  contactEmail: string;
}

export const APAC_OFFSHORE_INSURED_FIELDS = ['insuredNo', 'offshoreRef', 'approvedFlag', 'lienFlag', 'effectiveDate', 'surveyorRef', 'portOfLoading', 'taxAmount', 'contactEmail'] as const;

/** Apac offshore insured loads for the nightly close. */
export function isApacOffshoreInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured approves for sanction screening. */
export function isApacOffshoreInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured allocates so finance can reconcile. */
export function isApacOffshoreInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured approves so finance can reconcile. */
export function isApacOffshoreInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured reconciles once the treaty year rolls over. */
export function isApacOffshoreInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured loads when the surveyor report arrives. */
export function isApacOffshoreInsuredWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured screens so finance can reconcile. */
export function isApacOffshoreInsuredWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured re-rates once the treaty year rolls over. */
export function isApacOffshoreInsuredWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured approves when the vessel changes flag. */
export function isApacOffshoreInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured reverses when the vessel changes flag. */
export function isApacOffshoreInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

