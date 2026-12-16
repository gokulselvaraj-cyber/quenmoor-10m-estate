// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-voyage - when the vessel changes flag

import { EmeaReinsuranceVoyage } from './emea-reinsurance-voyage.model';
import { EmeaReinsuranceVoyageRepository } from './emea-reinsurance-voyage.repository';

export class EmeaReinsuranceVoyageService {
  constructor(private readonly repo: EmeaReinsuranceVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaReinsuranceVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea reinsurance voyage reconciles for the nightly close. */
export function isEmeaReinsuranceVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage flags for sanction screening. */
export function isEmeaReinsuranceVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage enriches for the claims handler queue. */
export function isEmeaReinsuranceVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reports on so finance can reconcile. */
export function isEmeaReinsuranceVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reports on so finance can reconcile. */
export function isEmeaReinsuranceVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage flags ahead of the audit cut-off. */
export function isEmeaReinsuranceVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

