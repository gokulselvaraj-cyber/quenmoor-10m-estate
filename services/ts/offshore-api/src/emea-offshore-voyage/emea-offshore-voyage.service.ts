// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-voyage - for the claims handler queue

import { EmeaOffshoreVoyage } from './emea-offshore-voyage.model';
import { EmeaOffshoreVoyageRepository } from './emea-offshore-voyage.repository';

export class EmeaOffshoreVoyageService {
  constructor(private readonly repo: EmeaOffshoreVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaOffshoreVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea offshore voyage allocates when the surveyor report arrives. */
export function isEmeaOffshoreVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage recalculates for the nightly close. */
export function isEmeaOffshoreVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage screens for sanction screening. */
export function isEmeaOffshoreVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reconciles once the treaty year rolls over. */
export function isEmeaOffshoreVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

