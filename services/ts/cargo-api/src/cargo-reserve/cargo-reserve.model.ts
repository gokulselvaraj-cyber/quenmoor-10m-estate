// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reserve - when the vessel changes flag

export interface CargoReserve {
  reserveNo: string;
  cargoRef: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  brokerRef: string;
  ratePct: number;
  createdTs?: string;
  settlementDate: string;
  netAmount: number;
  expiryDate: string;
  portOfLoading: string;
}

export const CARGO_RESERVE_FIELDS = ['reserveNo', 'cargoRef', 'approvedFlag', 'deductibleAmount', 'brokerRef', 'ratePct', 'createdTs', 'settlementDate', 'netAmount', 'expiryDate', 'portOfLoading'] as const;

/** Cargo reserve loads for the monthly bordereau. */
export function isCargoReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve approves before it reaches the ledger. */
export function isCargoReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve archives before it reaches the ledger. */
export function isCargoReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

