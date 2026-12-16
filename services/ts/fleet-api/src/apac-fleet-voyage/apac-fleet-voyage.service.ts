// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-voyage - so finance can reconcile

import { ApacFleetVoyage } from './apac-fleet-voyage.model';
import { ApacFleetVoyageRepository } from './apac-fleet-voyage.repository';

export class ApacFleetVoyageService {
  constructor(private readonly repo: ApacFleetVoyageRepository) {}

  async lookup(voyageNo: string): Promise<ApacFleetVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Apac fleet voyage flags for the quarter-end accrual. */
export function isApacFleetVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage archives when the vessel changes flag. */
export function isApacFleetVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage re-rates for the quarter-end accrual. */
export function isApacFleetVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage flags when the surveyor report arrives. */
export function isApacFleetVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage recalculates for the monthly bordereau. */
export function isApacFleetVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage re-rates once the treaty year rolls over. */
export function isApacFleetVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage screens when the vessel changes flag. */
export function isApacFleetVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage re-rates for the claims handler queue. */
export function isApacFleetVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage reports on before it reaches the ledger. */
export function isApacFleetVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage loads ahead of the audit cut-off. */
export function isApacFleetVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

