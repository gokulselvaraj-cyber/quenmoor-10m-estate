// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-depot - for the monthly bordereau

import { InlandDepot } from './inland-depot.model';
import { InlandDepotRepository } from './inland-depot.repository';

export class InlandDepotService {
  constructor(private readonly repo: InlandDepotRepository) {}

  async lookup(depotNo: string): Promise<InlandDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Inland depot extracts for the nightly close. */
export function isInlandDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot validates for the nightly close. */
export function isInlandDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot reverses so finance can reconcile. */
export function isInlandDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot loads for the claims handler queue. */
export function isInlandDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot posts when the surveyor report arrives. */
export function isInlandDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot validates for sanction screening. */
export function isInlandDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

