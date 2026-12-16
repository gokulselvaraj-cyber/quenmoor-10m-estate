// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-carrier - for the nightly close

export interface ApacReinsuranceCarrier {
  carrierNo: string;
  reinsuranceRef: string;
  remarks: string;
  approvedFlag: boolean;
  statusCode: string;
  perilCode: string;
  portOfLoading: string;
  surveyorRef: string;
  voyageRef: string;
  insuredName: string;
}

export const APAC_REINSURANCE_CARRIER_FIELDS = ['carrierNo', 'reinsuranceRef', 'remarks', 'approvedFlag', 'statusCode', 'perilCode', 'portOfLoading', 'surveyorRef', 'voyageRef', 'insuredName'] as const;

/** Apac reinsurance carrier flags for the quarter-end accrual. */
export function isApacReinsuranceCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier approves when the vessel changes flag. */
export function isApacReinsuranceCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier reports on for the monthly bordereau. */
export function isApacReinsuranceCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier recalculates for the monthly bordereau. */
export function isApacReinsuranceCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier loads for the nightly close. */
export function isApacReinsuranceCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier posts after the broker amends the slip. */
export function isApacReinsuranceCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier reports on for the monthly bordereau. */
export function isApacReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier flags when the vessel changes flag. */
export function isApacReinsuranceCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier validates when the vessel changes flag. */
export function isApacReinsuranceCarrierWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

