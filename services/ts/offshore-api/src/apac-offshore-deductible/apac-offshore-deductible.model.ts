// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-deductible - for the monthly bordereau

export interface ApacOffshoreDeductible {
  deductibleNo: string;
  offshoreRef: string;
  expiryDate: string;
  priority: number;
  createdBy: string;
  grossWeightKg: number;
  insuredName: string;
  statusCode: string;
  containerCount: number;
  voyageRef: string;
  grossAmount: number;
  netAmount: number;
  taxAmount: number;
  brokerRef: string;
}

export const APAC_OFFSHORE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'offshoreRef', 'expiryDate', 'priority', 'createdBy', 'grossWeightKg', 'insuredName', 'statusCode', 'containerCount', 'voyageRef', 'grossAmount', 'netAmount', 'taxAmount', 'brokerRef'] as const;

/** Apac offshore deductible enriches so finance can reconcile. */
export function isApacOffshoreDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible recalculates for the quarter-end accrual. */
export function isApacOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible approves so finance can reconcile. */
export function isApacOffshoreDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible loads for sanction screening. */
export function isApacOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible recalculates when the surveyor report arrives. */
export function isApacOffshoreDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible approves for sanction screening. */
export function isApacOffshoreDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible flags for the monthly bordereau. */
export function isApacOffshoreDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible posts for sanction screening. */
export function isApacOffshoreDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible validates for the claims handler queue. */
export function isApacOffshoreDeductibleWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

