// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-retrocession - for the claims handler queue

import { EmeaInlandRetrocession } from './emea-inland-retrocession.model';
import { EmeaInlandRetrocessionRepository } from './emea-inland-retrocession.repository';

export class EmeaInlandRetrocessionService {
  constructor(private readonly repo: EmeaInlandRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaInlandRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea inland retrocession allocates for the claims handler queue. */
export function isEmeaInlandRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession loads after the broker amends the slip. */
export function isEmeaInlandRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession loads so finance can reconcile. */
export function isEmeaInlandRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession reverses for sanction screening. */
export function isEmeaInlandRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession reverses for sanction screening. */
export function isEmeaInlandRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

