// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-voyage - when the surveyor report arrives

import { MarineVoyage } from './marine-voyage.model';
import { MarineVoyageRepository } from './marine-voyage.repository';

export class MarineVoyageService {
  constructor(private readonly repo: MarineVoyageRepository) {}

  async lookup(voyageNo: string): Promise<MarineVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Marine voyage reverses ahead of the audit cut-off. */
export function isMarineVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine voyage loads for sanction screening. */
export function isMarineVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine voyage reports on when the surveyor report arrives. */
export function isMarineVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine voyage posts for the nightly close. */
export function isMarineVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine voyage reverses before it reaches the ledger. */
export function isMarineVoyageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine voyage reports on after the broker amends the slip. */
export function isMarineVoyageWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine voyage loads once the treaty year rolls over. */
export function isMarineVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine voyage re-rates after the broker amends the slip. */
export function isMarineVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine voyage loads ahead of the audit cut-off. */
export function isMarineVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

