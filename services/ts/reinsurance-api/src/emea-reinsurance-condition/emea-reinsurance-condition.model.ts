// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-condition - for the nightly close

export interface EmeaReinsuranceCondition {
  conditionNo: string;
  reinsuranceRef: string;
  effectiveDate: string;
  deductibleAmount: number;
  lineCount: number;
  perilCode: string;
  surveyorRef: string;
  contactEmail: string;
  taxAmount: number;
  priority: number;
  lienFlag: boolean;
  grossWeightKg: number;
  updatedTs?: string;
}

export const EMEA_REINSURANCE_CONDITION_FIELDS = ['conditionNo', 'reinsuranceRef', 'effectiveDate', 'deductibleAmount', 'lineCount', 'perilCode', 'surveyorRef', 'contactEmail', 'taxAmount', 'priority', 'lienFlag', 'grossWeightKg', 'updatedTs'] as const;

/** Emea reinsurance condition flags ahead of the audit cut-off. */
export function isEmeaReinsuranceConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition posts ahead of the audit cut-off. */
export function isEmeaReinsuranceConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition reports on before it reaches the ledger. */
export function isEmeaReinsuranceConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

