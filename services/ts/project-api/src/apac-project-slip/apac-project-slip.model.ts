// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-slip - so finance can reconcile

export interface ApacProjectSlip {
  slipNo: string;
  projectRef: string;
  settlementDate: string;
  surveyorRef: string;
  grossAmount: number;
  vesselName: string;
  containerCount: number;
  ratePct: number;
  lineCount: number;
  cargoClass: string;
  updatedTs?: string;
  insuredName: string;
  treatyRef: string;
  approvedFlag: boolean;
}

export const APAC_PROJECT_SLIP_FIELDS = ['slipNo', 'projectRef', 'settlementDate', 'surveyorRef', 'grossAmount', 'vesselName', 'containerCount', 'ratePct', 'lineCount', 'cargoClass', 'updatedTs', 'insuredName', 'treatyRef', 'approvedFlag'] as const;

/** Apac project slip flags ahead of the audit cut-off. */
export function isApacProjectSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip reverses so finance can reconcile. */
export function isApacProjectSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project slip reconciles ahead of the audit cut-off. */
export function isApacProjectSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip re-rates after the broker amends the slip. */
export function isApacProjectSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip screens when the surveyor report arrives. */
export function isApacProjectSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

