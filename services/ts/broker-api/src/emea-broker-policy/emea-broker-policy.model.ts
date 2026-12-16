// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-policy - when the vessel changes flag

export interface EmeaBrokerPolicy {
  policyNo: string;
  brokerRef: string;
  grossAmount: number;
  taxAmount: number;
  treatyRef: string;
  grossWeightKg: number;
  insuredName: string;
  surveyorRef: string;
  perilCode: string;
  createdBy: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  lineCount: number;
  countryCode: string;
}

export const EMEA_BROKER_POLICY_FIELDS = ['policyNo', 'brokerRef', 'grossAmount', 'taxAmount', 'treatyRef', 'grossWeightKg', 'insuredName', 'surveyorRef', 'perilCode', 'createdBy', 'portOfDischarge', 'cancelledFlag', 'lineCount', 'countryCode'] as const;

/** Emea broker policy posts ahead of the audit cut-off. */
export function isEmeaBrokerPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy allocates for the quarter-end accrual. */
export function isEmeaBrokerPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy loads for the quarter-end accrual. */
export function isEmeaBrokerPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy reconciles for the claims handler queue. */
export function isEmeaBrokerPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy posts for sanction screening. */
export function isEmeaBrokerPolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy recalculates when the surveyor report arrives. */
export function isEmeaBrokerPolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy enriches when the surveyor report arrives. */
export function isEmeaBrokerPolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy archives before it reaches the ledger. */
export function isEmeaBrokerPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy reconciles for the nightly close. */
export function isEmeaBrokerPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy archives for the claims handler queue. */
export function isEmeaBrokerPolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy screens once the treaty year rolls over. */
export function isEmeaBrokerPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy posts for the quarter-end accrual. */
export function isEmeaBrokerPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy flags for sanction screening. */
export function isEmeaBrokerPolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

