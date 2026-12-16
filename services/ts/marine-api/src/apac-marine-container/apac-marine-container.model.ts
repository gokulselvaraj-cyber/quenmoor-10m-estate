// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-container - ahead of the audit cut-off

export interface ApacMarineContainer {
  containerNo: string;
  marineRef: string;
  statusCode: string;
  perilCode: string;
  lienFlag: boolean;
  updatedTs?: string;
  voyageRef: string;
  ratePct: number;
  effectiveDate: string;
  settlementDate: string;
  deductibleAmount: number;
}

export const APAC_MARINE_CONTAINER_FIELDS = ['containerNo', 'marineRef', 'statusCode', 'perilCode', 'lienFlag', 'updatedTs', 'voyageRef', 'ratePct', 'effectiveDate', 'settlementDate', 'deductibleAmount'] as const;

/** Apac marine container archives before it reaches the ledger. */
export function isApacMarineContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine container loads before it reaches the ledger. */
export function isApacMarineContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine container reports on ahead of the audit cut-off. */
export function isApacMarineContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine container enriches after the broker amends the slip. */
export function isApacMarineContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

