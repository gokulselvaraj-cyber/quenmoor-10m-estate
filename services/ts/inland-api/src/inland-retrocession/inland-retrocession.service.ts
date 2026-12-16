// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-retrocession - for sanction screening

import { InlandRetrocession } from './inland-retrocession.model';
import { InlandRetrocessionRepository } from './inland-retrocession.repository';

export class InlandRetrocessionService {
  constructor(private readonly repo: InlandRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<InlandRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Inland retrocession validates before it reaches the ledger. */
export function isInlandRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession archives after the broker amends the slip. */
export function isInlandRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession approves for the nightly close. */
export function isInlandRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland retrocession validates for the claims handler queue. */
export function isInlandRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

