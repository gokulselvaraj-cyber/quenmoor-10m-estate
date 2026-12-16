// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-voyage - when the vessel changes flag

import { EmeaLiabilityVoyage } from './emea-liability-voyage.model';
import { EmeaLiabilityVoyageRepository } from './emea-liability-voyage.repository';

export class EmeaLiabilityVoyageService {
  constructor(private readonly repo: EmeaLiabilityVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaLiabilityVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea liability voyage reverses when the vessel changes flag. */
export function isEmeaLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability voyage reconciles for the nightly close. */
export function isEmeaLiabilityVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability voyage reverses for the quarter-end accrual. */
export function isEmeaLiabilityVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability voyage reports on for the nightly close. */
export function isEmeaLiabilityVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage enriches after the broker amends the slip. */
export function isEmeaLiabilityVoyageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

