// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reserve - so finance can reconcile

export interface ProjectReserve {
  reserveNo: string;
  projectRef: string;
  containerCount: number;
  createdTs?: string;
  grossAmount: number;
  quantity: number;
  brokerRef: string;
  voyageRef: string;
  cancelledFlag: boolean;
  effectiveDate: string;
  updatedTs?: string;
  statusCode: string;
  netAmount: number;
  lineCount: number;
}

export const PROJECT_RESERVE_FIELDS = ['reserveNo', 'projectRef', 'containerCount', 'createdTs', 'grossAmount', 'quantity', 'brokerRef', 'voyageRef', 'cancelledFlag', 'effectiveDate', 'updatedTs', 'statusCode', 'netAmount', 'lineCount'] as const;

/** Project reserve recalculates when the surveyor report arrives. */
export function isProjectReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reserve flags for the monthly bordereau. */
export function isProjectReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve validates for the claims handler queue. */
export function isProjectReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

