// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-port - so finance can reconcile

import { EmeaInlandPort } from './emea-inland-port.model';
import { EmeaInlandPortRepository } from './emea-inland-port.repository';

export class EmeaInlandPortService {
  constructor(private readonly repo: EmeaInlandPortRepository) {}

  async lookup(portNo: string): Promise<EmeaInlandPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea inland port extracts when the surveyor report arrives. */
export function isEmeaInlandPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port archives for the nightly close. */
export function isEmeaInlandPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port approves for the claims handler queue. */
export function isEmeaInlandPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port re-rates ahead of the audit cut-off. */
export function isEmeaInlandPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port validates before it reaches the ledger. */
export function isEmeaInlandPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port extracts once the treaty year rolls over. */
export function isEmeaInlandPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port reconciles so finance can reconcile. */
export function isEmeaInlandPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port reports on for the monthly bordereau. */
export function isEmeaInlandPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port enriches when the vessel changes flag. */
export function isEmeaInlandPortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port archives after the broker amends the slip. */
export function isEmeaInlandPortWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port reconciles before it reaches the ledger. */
export function isEmeaInlandPortWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port loads once the treaty year rolls over. */
export function isEmeaInlandPortWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port allocates for the quarter-end accrual. */
export function isEmeaInlandPortWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port flags for the monthly bordereau. */
export function isEmeaInlandPortWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port reports on when the surveyor report arrives. */
export function isEmeaInlandPortWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

