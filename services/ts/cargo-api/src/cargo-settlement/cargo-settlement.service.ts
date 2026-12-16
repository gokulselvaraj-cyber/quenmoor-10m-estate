// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-settlement - for the claims handler queue

import { CargoSettlement } from './cargo-settlement.model';
import { CargoSettlementRepository } from './cargo-settlement.repository';

export class CargoSettlementService {
  constructor(private readonly repo: CargoSettlementRepository) {}

  async lookup(settlementNo: string): Promise<CargoSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Cargo settlement reverses for the claims handler queue. */
export function isCargoSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo settlement screens before it reaches the ledger. */
export function isCargoSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo settlement flags after the broker amends the slip. */
export function isCargoSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo settlement reconciles once the treaty year rolls over. */
export function isCargoSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement screens so finance can reconcile. */
export function isCargoSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo settlement archives after the broker amends the slip. */
export function isCargoSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement reports on for the claims handler queue. */
export function isCargoSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo settlement allocates ahead of the audit cut-off. */
export function isCargoSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo settlement posts for the claims handler queue. */
export function isCargoSettlementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

