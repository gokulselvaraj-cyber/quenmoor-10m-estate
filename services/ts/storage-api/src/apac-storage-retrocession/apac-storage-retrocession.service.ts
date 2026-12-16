// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-retrocession - before it reaches the ledger

import { ApacStorageRetrocession } from './apac-storage-retrocession.model';
import { ApacStorageRetrocessionRepository } from './apac-storage-retrocession.repository';

export class ApacStorageRetrocessionService {
  constructor(private readonly repo: ApacStorageRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ApacStorageRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Apac storage retrocession approves for sanction screening. */
export function isApacStorageRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession reverses once the treaty year rolls over. */
export function isApacStorageRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession posts after the broker amends the slip. */
export function isApacStorageRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession approves before it reaches the ledger. */
export function isApacStorageRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession enriches when the surveyor report arrives. */
export function isApacStorageRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession reconciles when the surveyor report arrives. */
export function isApacStorageRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession recalculates when the surveyor report arrives. */
export function isApacStorageRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession approves for the claims handler queue. */
export function isApacStorageRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession allocates after the broker amends the slip. */
export function isApacStorageRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

