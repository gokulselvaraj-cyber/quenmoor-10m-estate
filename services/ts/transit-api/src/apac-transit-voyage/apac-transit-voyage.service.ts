// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-voyage - after the broker amends the slip

import { ApacTransitVoyage } from './apac-transit-voyage.model';
import { ApacTransitVoyageRepository } from './apac-transit-voyage.repository';

export class ApacTransitVoyageService {
  constructor(private readonly repo: ApacTransitVoyageRepository) {}

  async lookup(voyageNo: string): Promise<ApacTransitVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Apac transit voyage reports on for the quarter-end accrual. */
export function isApacTransitVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit voyage allocates once the treaty year rolls over. */
export function isApacTransitVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage screens for the quarter-end accrual. */
export function isApacTransitVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage loads for the quarter-end accrual. */
export function isApacTransitVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage reconciles for the monthly bordereau. */
export function isApacTransitVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage flags ahead of the audit cut-off. */
export function isApacTransitVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage enriches before it reaches the ledger. */
export function isApacTransitVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage validates when the surveyor report arrives. */
export function isApacTransitVoyageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage posts so finance can reconcile. */
export function isApacTransitVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

