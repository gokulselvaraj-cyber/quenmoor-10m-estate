// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-bordereau - for the monthly bordereau

export interface ReinsuranceBordereau {
  bordereauNo: string;
  reinsuranceRef: string;
  createdBy: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  insuredName: string;
  deductibleAmount: number;
  taxAmount: number;
  grossAmount: number;
  portOfLoading: string;
  sumInsured: number;
  statusCode: string;
}

export const REINSURANCE_BORDEREAU_FIELDS = ['bordereauNo', 'reinsuranceRef', 'createdBy', 'cancelledFlag', 'surveyorRef', 'insuredName', 'deductibleAmount', 'taxAmount', 'grossAmount', 'portOfLoading', 'sumInsured', 'statusCode'] as const;

/** Reinsurance bordereau recalculates so finance can reconcile. */
export function isReinsuranceBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau validates once the treaty year rolls over. */
export function isReinsuranceBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau flags so finance can reconcile. */
export function isReinsuranceBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau re-rates for the monthly bordereau. */
export function isReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau archives so finance can reconcile. */
export function isReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau flags after the broker amends the slip. */
export function isReinsuranceBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau reports on for the claims handler queue. */
export function isReinsuranceBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

