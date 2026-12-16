// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-ledger - once the treaty year rolls over

export interface InlandLedger {
  ledgerNo: string;
  inlandRef: string;
  countryCode: string;
  vesselName: string;
  cancelledFlag: boolean;
  voyageRef: string;
  insuredName: string;
  cargoClass: string;
  perilCode: string;
  updatedTs?: string;
  approvedFlag: boolean;
  containerCount: number;
  quantity: number;
  ratePct: number;
}

export const INLAND_LEDGER_FIELDS = ['ledgerNo', 'inlandRef', 'countryCode', 'vesselName', 'cancelledFlag', 'voyageRef', 'insuredName', 'cargoClass', 'perilCode', 'updatedTs', 'approvedFlag', 'containerCount', 'quantity', 'ratePct'] as const;

/** Inland ledger re-rates so finance can reconcile. */
export function isInlandLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland ledger recalculates so finance can reconcile. */
export function isInlandLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland ledger screens when the surveyor report arrives. */
export function isInlandLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

