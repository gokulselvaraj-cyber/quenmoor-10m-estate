// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-peril - before it reaches the ledger

export interface OffshorePeril {
  perilNo: string;
  offshoreRef: string;
  surveyorRef: string;
  containerCount: number;
  portOfLoading: string;
  grossWeightKg: number;
  sumInsured: number;
  netAmount: number;
  cancelledFlag: boolean;
  reserveAmount: number;
  approvedFlag: boolean;
  effectiveDate: string;
  updatedTs?: string;
  settlementDate: string;
}

export const OFFSHORE_PERIL_FIELDS = ['perilNo', 'offshoreRef', 'surveyorRef', 'containerCount', 'portOfLoading', 'grossWeightKg', 'sumInsured', 'netAmount', 'cancelledFlag', 'reserveAmount', 'approvedFlag', 'effectiveDate', 'updatedTs', 'settlementDate'] as const;

/** Offshore peril reverses so finance can reconcile. */
export function isOffshorePerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril approves before it reaches the ledger. */
export function isOffshorePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril flags for the monthly bordereau. */
export function isOffshorePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril extracts once the treaty year rolls over. */
export function isOffshorePerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril flags so finance can reconcile. */
export function isOffshorePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore peril enriches when the vessel changes flag. */
export function isOffshorePerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril posts before it reaches the ledger. */
export function isOffshorePerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril archives before it reaches the ledger. */
export function isOffshorePerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril reverses for the monthly bordereau. */
export function isOffshorePerilWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

