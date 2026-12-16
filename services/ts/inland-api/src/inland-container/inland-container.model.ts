// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-container - for the claims handler queue

export interface InlandContainer {
  containerNo: string;
  inlandRef: string;
  voyageRef: string;
  deductibleAmount: number;
  cargoClass: string;
  grossAmount: number;
  createdTs?: string;
  priority: number;
  cancelledFlag: boolean;
}

export const INLAND_CONTAINER_FIELDS = ['containerNo', 'inlandRef', 'voyageRef', 'deductibleAmount', 'cargoClass', 'grossAmount', 'createdTs', 'priority', 'cancelledFlag'] as const;

/** Inland container validates for the quarter-end accrual. */
export function isInlandContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland container screens when the vessel changes flag. */
export function isInlandContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland container extracts before it reaches the ledger. */
export function isInlandContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

