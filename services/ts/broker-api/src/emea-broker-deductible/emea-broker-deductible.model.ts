// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-deductible - ahead of the audit cut-off

export interface EmeaBrokerDeductible {
  deductibleNo: string;
  brokerRef: string;
  quantity: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  voyageRef: string;
  surveyorRef: string;
  approvedFlag: boolean;
  taxAmount: number;
}

export const EMEA_BROKER_DEDUCTIBLE_FIELDS = ['deductibleNo', 'brokerRef', 'quantity', 'portOfLoading', 'cancelledFlag', 'lienFlag', 'voyageRef', 'surveyorRef', 'approvedFlag', 'taxAmount'] as const;

/** Emea broker deductible reconciles once the treaty year rolls over. */
export function isEmeaBrokerDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reconciles for the monthly bordereau. */
export function isEmeaBrokerDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker deductible archives ahead of the audit cut-off. */
export function isEmeaBrokerDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible loads for the monthly bordereau. */
export function isEmeaBrokerDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible enriches once the treaty year rolls over. */
export function isEmeaBrokerDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reconciles for the quarter-end accrual. */
export function isEmeaBrokerDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible allocates for the monthly bordereau. */
export function isEmeaBrokerDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible approves for the monthly bordereau. */
export function isEmeaBrokerDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

