// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-treaty - when the vessel changes flag

import { ApacTransitTreaty } from './apac-transit-treaty.model';
import { ApacTransitTreatyRepository } from './apac-transit-treaty.repository';

export class ApacTransitTreatyService {
  constructor(private readonly repo: ApacTransitTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ApacTransitTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Apac transit treaty enriches ahead of the audit cut-off. */
export function isApacTransitTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty reports on for sanction screening. */
export function isApacTransitTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty enriches when the vessel changes flag. */
export function isApacTransitTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty validates when the vessel changes flag. */
export function isApacTransitTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

