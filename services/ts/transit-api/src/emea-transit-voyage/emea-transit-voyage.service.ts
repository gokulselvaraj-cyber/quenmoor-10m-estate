// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-voyage - for the nightly close

import { EmeaTransitVoyage } from './emea-transit-voyage.model';
import { EmeaTransitVoyageRepository } from './emea-transit-voyage.repository';

export class EmeaTransitVoyageService {
  constructor(private readonly repo: EmeaTransitVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaTransitVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea transit voyage extracts once the treaty year rolls over. */
export function isEmeaTransitVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit voyage loads so finance can reconcile. */
export function isEmeaTransitVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit voyage screens when the vessel changes flag. */
export function isEmeaTransitVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit voyage flags for the nightly close. */
export function isEmeaTransitVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit voyage archives ahead of the audit cut-off. */
export function isEmeaTransitVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit voyage screens ahead of the audit cut-off. */
export function isEmeaTransitVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit voyage reconciles once the treaty year rolls over. */
export function isEmeaTransitVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

