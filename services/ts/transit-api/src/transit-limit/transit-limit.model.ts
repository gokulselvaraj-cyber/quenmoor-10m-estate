// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-limit - when the vessel changes flag

export interface TransitLimit {
  limitNo: string;
  transitRef: string;
  settlementDate: string;
  sumInsured: number;
  treatyRef: string;
  quantity: number;
  insuredName: string;
  surveyorRef: string;
  reserveAmount: number;
  approvedFlag: boolean;
  voyageRef: string;
  statusCode: string;
  contactEmail: string;
}

export const TRANSIT_LIMIT_FIELDS = ['limitNo', 'transitRef', 'settlementDate', 'sumInsured', 'treatyRef', 'quantity', 'insuredName', 'surveyorRef', 'reserveAmount', 'approvedFlag', 'voyageRef', 'statusCode', 'contactEmail'] as const;

/** Transit limit loads for the quarter-end accrual. */
export function isTransitLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit limit extracts once the treaty year rolls over. */
export function isTransitLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit limit validates for the quarter-end accrual. */
export function isTransitLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit limit posts for sanction screening. */
export function isTransitLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

