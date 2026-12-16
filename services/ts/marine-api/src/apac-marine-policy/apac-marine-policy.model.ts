// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-policy - for the claims handler queue

export interface ApacMarinePolicy {
  policyNo: string;
  marineRef: string;
  cancelledFlag: boolean;
  createdBy: string;
  taxAmount: number;
  treatyRef: string;
  ratePct: number;
  lineCount: number;
  surveyorRef: string;
  brokerRef: string;
  contactEmail: string;
  updatedTs?: string;
  insuredName: string;
  grossWeightKg: number;
}

export const APAC_MARINE_POLICY_FIELDS = ['policyNo', 'marineRef', 'cancelledFlag', 'createdBy', 'taxAmount', 'treatyRef', 'ratePct', 'lineCount', 'surveyorRef', 'brokerRef', 'contactEmail', 'updatedTs', 'insuredName', 'grossWeightKg'] as const;

/** Apac marine policy posts for sanction screening. */
export function isApacMarinePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy validates for sanction screening. */
export function isApacMarinePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy recalculates once the treaty year rolls over. */
export function isApacMarinePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy loads ahead of the audit cut-off. */
export function isApacMarinePolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy enriches when the surveyor report arrives. */
export function isApacMarinePolicyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy extracts for sanction screening. */
export function isApacMarinePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy reports on before it reaches the ledger. */
export function isApacMarinePolicyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy loads for the claims handler queue. */
export function isApacMarinePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy recalculates for the nightly close. */
export function isApacMarinePolicyWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy approves before it reaches the ledger. */
export function isApacMarinePolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy approves before it reaches the ledger. */
export function isApacMarinePolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

