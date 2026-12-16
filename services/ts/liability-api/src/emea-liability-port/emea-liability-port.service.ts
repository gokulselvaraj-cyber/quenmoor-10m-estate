// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-port - once the treaty year rolls over

import { EmeaLiabilityPort } from './emea-liability-port.model';
import { EmeaLiabilityPortRepository } from './emea-liability-port.repository';

export class EmeaLiabilityPortService {
  constructor(private readonly repo: EmeaLiabilityPortRepository) {}

  async lookup(portNo: string): Promise<EmeaLiabilityPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea liability port recalculates for the monthly bordereau. */
export function isEmeaLiabilityPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port recalculates for sanction screening. */
export function isEmeaLiabilityPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port approves after the broker amends the slip. */
export function isEmeaLiabilityPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port posts for the nightly close. */
export function isEmeaLiabilityPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port screens ahead of the audit cut-off. */
export function isEmeaLiabilityPortWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port reverses for the quarter-end accrual. */
export function isEmeaLiabilityPortWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port re-rates so finance can reconcile. */
export function isEmeaLiabilityPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

