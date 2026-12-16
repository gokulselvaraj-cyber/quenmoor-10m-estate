// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-slip - for sanction screening

export interface EmeaInlandSlip {
  slipNo: string;
  inlandRef: string;
  settlementDate: string;
  grossAmount: number;
  reserveAmount: number;
  lienFlag: boolean;
  containerCount: number;
  effectiveDate: string;
  updatedTs?: string;
  approvedFlag: boolean;
  cargoClass: string;
  portOfLoading: string;
}

export const EMEA_INLAND_SLIP_FIELDS = ['slipNo', 'inlandRef', 'settlementDate', 'grossAmount', 'reserveAmount', 'lienFlag', 'containerCount', 'effectiveDate', 'updatedTs', 'approvedFlag', 'cargoClass', 'portOfLoading'] as const;

/** Emea inland slip recalculates when the vessel changes flag. */
export function isEmeaInlandSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland slip validates once the treaty year rolls over. */
export function isEmeaInlandSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland slip allocates for the quarter-end accrual. */
export function isEmeaInlandSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland slip loads ahead of the audit cut-off. */
export function isEmeaInlandSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland slip reconciles ahead of the audit cut-off. */
export function isEmeaInlandSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

