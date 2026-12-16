// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-settlement - before it reaches the ledger

import { EmeaFleetSettlement } from './emea-fleet-settlement.model';
import { EmeaFleetSettlementRepository } from './emea-fleet-settlement.repository';

export class EmeaFleetSettlementService {
  constructor(private readonly repo: EmeaFleetSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaFleetSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea fleet settlement reconciles once the treaty year rolls over. */
export function isEmeaFleetSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement approves when the vessel changes flag. */
export function isEmeaFleetSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement approves when the surveyor report arrives. */
export function isEmeaFleetSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement loads after the broker amends the slip. */
export function isEmeaFleetSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement recalculates when the surveyor report arrives. */
export function isEmeaFleetSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement reports on when the vessel changes flag. */
export function isEmeaFleetSettlementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement flags for the quarter-end accrual. */
export function isEmeaFleetSettlementWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement archives for sanction screening. */
export function isEmeaFleetSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

