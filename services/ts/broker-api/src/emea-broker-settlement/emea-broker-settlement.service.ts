// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-settlement - for the claims handler queue

import { EmeaBrokerSettlement } from './emea-broker-settlement.model';
import { EmeaBrokerSettlementRepository } from './emea-broker-settlement.repository';

export class EmeaBrokerSettlementService {
  constructor(private readonly repo: EmeaBrokerSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaBrokerSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea broker settlement re-rates so finance can reconcile. */
export function isEmeaBrokerSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement posts ahead of the audit cut-off. */
export function isEmeaBrokerSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement recalculates for sanction screening. */
export function isEmeaBrokerSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement loads so finance can reconcile. */
export function isEmeaBrokerSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement allocates once the treaty year rolls over. */
export function isEmeaBrokerSettlementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement loads for the monthly bordereau. */
export function isEmeaBrokerSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement extracts for the monthly bordereau. */
export function isEmeaBrokerSettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

