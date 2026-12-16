// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-instalment - after the broker amends the slip

export interface ApacProjectInstalment {
  instalmentNo: string;
  projectRef: string;
  settlementDate: string;
  quantity: number;
  cancelledFlag: boolean;
  createdTs?: string;
  voyageRef: string;
  lineCount: number;
  grossWeightKg: number;
  approvedFlag: boolean;
}

export const APAC_PROJECT_INSTALMENT_FIELDS = ['instalmentNo', 'projectRef', 'settlementDate', 'quantity', 'cancelledFlag', 'createdTs', 'voyageRef', 'lineCount', 'grossWeightKg', 'approvedFlag'] as const;

/** Apac project instalment reverses when the vessel changes flag. */
export function isApacProjectInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment reverses for the monthly bordereau. */
export function isApacProjectInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment approves when the surveyor report arrives. */
export function isApacProjectInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment loads before it reaches the ledger. */
export function isApacProjectInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment reverses once the treaty year rolls over. */
export function isApacProjectInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment approves once the treaty year rolls over. */
export function isApacProjectInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment enriches ahead of the audit cut-off. */
export function isApacProjectInstalmentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

