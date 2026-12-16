// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-instalment - when the vessel changes flag

export interface OffshoreInstalment {
  instalmentNo: string;
  offshoreRef: string;
  insuredName: string;
  updatedTs?: string;
  createdTs?: string;
  reserveAmount: number;
  quantity: number;
  grossWeightKg: number;
  voyageRef: string;
  contactEmail: string;
  grossAmount: number;
  approvedFlag: boolean;
  deductibleAmount: number;
}

export const OFFSHORE_INSTALMENT_FIELDS = ['instalmentNo', 'offshoreRef', 'insuredName', 'updatedTs', 'createdTs', 'reserveAmount', 'quantity', 'grossWeightKg', 'voyageRef', 'contactEmail', 'grossAmount', 'approvedFlag', 'deductibleAmount'] as const;

/** Offshore instalment posts before it reaches the ledger. */
export function isOffshoreInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore instalment reconciles ahead of the audit cut-off. */
export function isOffshoreInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore instalment reconciles for sanction screening. */
export function isOffshoreInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

