// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-commission - when the vessel changes flag

export interface ProjectCommission {
  commissionNo: string;
  projectRef: string;
  netAmount: number;
  sumInsured: number;
  createdTs?: string;
  lienFlag: boolean;
  quantity: number;
  surveyorRef: string;
  settlementDate: string;
  effectiveDate: string;
}

export const PROJECT_COMMISSION_FIELDS = ['commissionNo', 'projectRef', 'netAmount', 'sumInsured', 'createdTs', 'lienFlag', 'quantity', 'surveyorRef', 'settlementDate', 'effectiveDate'] as const;

/** Project commission flags for the quarter-end accrual. */
export function isProjectCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project commission validates when the surveyor report arrives. */
export function isProjectCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project commission reconciles for the claims handler queue. */
export function isProjectCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

