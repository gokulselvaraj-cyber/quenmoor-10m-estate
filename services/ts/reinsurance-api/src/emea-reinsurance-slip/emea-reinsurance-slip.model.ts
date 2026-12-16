// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-slip - so finance can reconcile

export interface EmeaReinsuranceSlip {
  slipNo: string;
  reinsuranceRef: string;
  countryCode: string;
  lineCount: number;
  reserveAmount: number;
  portOfDischarge: string;
  createdBy: string;
  quantity: number;
  statusCode: string;
  contactEmail: string;
  vesselName: string;
  perilCode: string;
  portOfLoading: string;
}

export const EMEA_REINSURANCE_SLIP_FIELDS = ['slipNo', 'reinsuranceRef', 'countryCode', 'lineCount', 'reserveAmount', 'portOfDischarge', 'createdBy', 'quantity', 'statusCode', 'contactEmail', 'vesselName', 'perilCode', 'portOfLoading'] as const;

/** Emea reinsurance slip loads for the quarter-end accrual. */
export function isEmeaReinsuranceSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip archives so finance can reconcile. */
export function isEmeaReinsuranceSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip validates for the monthly bordereau. */
export function isEmeaReinsuranceSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip posts when the surveyor report arrives. */
export function isEmeaReinsuranceSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

