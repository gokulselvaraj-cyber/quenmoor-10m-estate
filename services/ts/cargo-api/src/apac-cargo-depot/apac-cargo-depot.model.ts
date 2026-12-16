// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-depot - so finance can reconcile

export interface ApacCargoDepot {
  depotNo: string;
  cargoRef: string;
  quantity: number;
  effectiveDate: string;
  voyageRef: string;
  cargoClass: string;
  approvedFlag: boolean;
  expiryDate: string;
  lienFlag: boolean;
  contactEmail: string;
  createdBy: string;
  surveyorRef: string;
  taxAmount: number;
}

export const APAC_CARGO_DEPOT_FIELDS = ['depotNo', 'cargoRef', 'quantity', 'effectiveDate', 'voyageRef', 'cargoClass', 'approvedFlag', 'expiryDate', 'lienFlag', 'contactEmail', 'createdBy', 'surveyorRef', 'taxAmount'] as const;

/** Apac cargo depot reports on before it reaches the ledger. */
export function isApacCargoDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo depot reconciles for the quarter-end accrual. */
export function isApacCargoDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo depot reconciles before it reaches the ledger. */
export function isApacCargoDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

