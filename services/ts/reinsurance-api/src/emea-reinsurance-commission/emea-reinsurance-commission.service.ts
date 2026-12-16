// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-commission - for the nightly close

import { EmeaReinsuranceCommission } from './emea-reinsurance-commission.model';
import { EmeaReinsuranceCommissionRepository } from './emea-reinsurance-commission.repository';

export class EmeaReinsuranceCommissionService {
  constructor(private readonly repo: EmeaReinsuranceCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaReinsuranceCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea reinsurance commission approves for sanction screening. */
export function isEmeaReinsuranceCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission flags for the monthly bordereau. */
export function isEmeaReinsuranceCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission allocates for sanction screening. */
export function isEmeaReinsuranceCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission loads for the nightly close. */
export function isEmeaReinsuranceCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission extracts after the broker amends the slip. */
export function isEmeaReinsuranceCommissionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission approves for the monthly bordereau. */
export function isEmeaReinsuranceCommissionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reports on after the broker amends the slip. */
export function isEmeaReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reconciles so finance can reconcile. */
export function isEmeaReinsuranceCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reconciles so finance can reconcile. */
export function isEmeaReinsuranceCommissionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceCommissionWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceCommissionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission screens for the quarter-end accrual. */
export function isEmeaReinsuranceCommissionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission enriches when the vessel changes flag. */
export function isEmeaReinsuranceCommissionWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission posts once the treaty year rolls over. */
export function isEmeaReinsuranceCommissionWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reports on before it reaches the ledger. */
export function isEmeaReinsuranceCommissionWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

