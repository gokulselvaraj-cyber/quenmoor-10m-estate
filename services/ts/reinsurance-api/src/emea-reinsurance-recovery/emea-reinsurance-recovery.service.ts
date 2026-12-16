// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-recovery - when the surveyor report arrives

import { EmeaReinsuranceRecovery } from './emea-reinsurance-recovery.model';
import { EmeaReinsuranceRecoveryRepository } from './emea-reinsurance-recovery.repository';

export class EmeaReinsuranceRecoveryService {
  constructor(private readonly repo: EmeaReinsuranceRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaReinsuranceRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea reinsurance recovery recalculates so finance can reconcile. */
export function isEmeaReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reverses so finance can reconcile. */
export function isEmeaReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery recalculates so finance can reconcile. */
export function isEmeaReinsuranceRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery approves for sanction screening. */
export function isEmeaReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reconciles after the broker amends the slip. */
export function isEmeaReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reports on once the treaty year rolls over. */
export function isEmeaReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

