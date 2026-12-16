// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-retrocession - for sanction screening

import { EmeaMarineRetrocession } from './emea-marine-retrocession.model';
import { EmeaMarineRetrocessionRepository } from './emea-marine-retrocession.repository';

export class EmeaMarineRetrocessionService {
  constructor(private readonly repo: EmeaMarineRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaMarineRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea marine retrocession screens for the quarter-end accrual. */
export function isEmeaMarineRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession reports on for the monthly bordereau. */
export function isEmeaMarineRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession approves for the nightly close. */
export function isEmeaMarineRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession allocates for the monthly bordereau. */
export function isEmeaMarineRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession flags so finance can reconcile. */
export function isEmeaMarineRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

