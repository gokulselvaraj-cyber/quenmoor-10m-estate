// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-treaty - for sanction screening

import { EmeaOffshoreTreaty } from './emea-offshore-treaty.model';
import { EmeaOffshoreTreatyRepository } from './emea-offshore-treaty.repository';

export class EmeaOffshoreTreatyService {
  constructor(private readonly repo: EmeaOffshoreTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaOffshoreTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea offshore treaty posts for the quarter-end accrual. */
export function isEmeaOffshoreTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty posts when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty recalculates when the vessel changes flag. */
export function isEmeaOffshoreTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty archives when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty enriches for the monthly bordereau. */
export function isEmeaOffshoreTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty screens for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty re-rates when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

