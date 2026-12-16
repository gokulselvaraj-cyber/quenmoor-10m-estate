// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-depot - ahead of the audit cut-off

import { ApacMarineDepot } from './apac-marine-depot.model';
import { ApacMarineDepotRepository } from './apac-marine-depot.repository';

export class ApacMarineDepotService {
  constructor(private readonly repo: ApacMarineDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacMarineDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac marine depot enriches so finance can reconcile. */
export function isApacMarineDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine depot re-rates for sanction screening. */
export function isApacMarineDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine depot reports on for the nightly close. */
export function isApacMarineDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine depot re-rates for the nightly close. */
export function isApacMarineDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

