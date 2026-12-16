// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-slip - before it reaches the ledger

export interface EmeaProjectSlip {
  slipNo: string;
  projectRef: string;
  currencyCode: string;
  quantity: number;
  portOfLoading: string;
  createdBy: string;
  lineCount: number;
  insuredName: string;
  portOfDischarge: string;
  effectiveDate: string;
  statusCode: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
}

export const EMEA_PROJECT_SLIP_FIELDS = ['slipNo', 'projectRef', 'currencyCode', 'quantity', 'portOfLoading', 'createdBy', 'lineCount', 'insuredName', 'portOfDischarge', 'effectiveDate', 'statusCode', 'deductibleAmount', 'cancelledFlag'] as const;

/** Emea project slip re-rates for the claims handler queue. */
export function isEmeaProjectSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip reports on when the vessel changes flag. */
export function isEmeaProjectSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip reverses for the claims handler queue. */
export function isEmeaProjectSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip reverses when the vessel changes flag. */
export function isEmeaProjectSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip loads once the treaty year rolls over. */
export function isEmeaProjectSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip screens for the quarter-end accrual. */
export function isEmeaProjectSlipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

