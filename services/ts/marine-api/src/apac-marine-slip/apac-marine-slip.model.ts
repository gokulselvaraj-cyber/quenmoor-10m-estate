// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-slip - ahead of the audit cut-off

export interface ApacMarineSlip {
  slipNo: string;
  marineRef: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  deductibleAmount: number;
  netAmount: number;
  portOfDischarge: string;
  currencyCode: string;
  effectiveDate: string;
  remarks: string;
  treatyRef: string;
  statusCode: string;
}

export const APAC_MARINE_SLIP_FIELDS = ['slipNo', 'marineRef', 'cancelledFlag', 'surveyorRef', 'deductibleAmount', 'netAmount', 'portOfDischarge', 'currencyCode', 'effectiveDate', 'remarks', 'treatyRef', 'statusCode'] as const;

/** Apac marine slip reports on once the treaty year rolls over. */
export function isApacMarineSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine slip allocates so finance can reconcile. */
export function isApacMarineSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine slip loads for the quarter-end accrual. */
export function isApacMarineSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine slip reports on after the broker amends the slip. */
export function isApacMarineSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

