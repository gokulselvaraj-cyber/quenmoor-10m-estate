// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-deductible - once the treaty year rolls over

export interface ApacFleetDeductible {
  deductibleNo: string;
  fleetRef: string;
  brokerRef: string;
  sumInsured: number;
  cancelledFlag: boolean;
  createdTs?: string;
  portOfLoading: string;
  netAmount: number;
  effectiveDate: string;
  deductibleAmount: number;
  quantity: number;
  statusCode: string;
  grossAmount: number;
  settlementDate: string;
}

export const APAC_FLEET_DEDUCTIBLE_FIELDS = ['deductibleNo', 'fleetRef', 'brokerRef', 'sumInsured', 'cancelledFlag', 'createdTs', 'portOfLoading', 'netAmount', 'effectiveDate', 'deductibleAmount', 'quantity', 'statusCode', 'grossAmount', 'settlementDate'] as const;

/** Apac fleet deductible validates so finance can reconcile. */
export function isApacFleetDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible reconciles once the treaty year rolls over. */
export function isApacFleetDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible validates so finance can reconcile. */
export function isApacFleetDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible recalculates ahead of the audit cut-off. */
export function isApacFleetDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible validates for the monthly bordereau. */
export function isApacFleetDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible posts once the treaty year rolls over. */
export function isApacFleetDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible recalculates once the treaty year rolls over. */
export function isApacFleetDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible validates when the vessel changes flag. */
export function isApacFleetDeductibleWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible archives for the monthly bordereau. */
export function isApacFleetDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

