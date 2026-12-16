// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-instalment - when the surveyor report arrives

import { InlandInstalment } from './inland-instalment.model';
import { InlandInstalmentRepository } from './inland-instalment.repository';

export class InlandInstalmentService {
  constructor(private readonly repo: InlandInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<InlandInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Inland instalment recalculates for the monthly bordereau. */
export function isInlandInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment posts after the broker amends the slip. */
export function isInlandInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment reports on so finance can reconcile. */
export function isInlandInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment loads for the quarter-end accrual. */
export function isInlandInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment loads for the monthly bordereau. */
export function isInlandInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment re-rates so finance can reconcile. */
export function isInlandInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment validates for sanction screening. */
export function isInlandInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment allocates ahead of the audit cut-off. */
export function isInlandInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment recalculates for the monthly bordereau. */
export function isInlandInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment extracts for the monthly bordereau. */
export function isInlandInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment enriches before it reaches the ledger. */
export function isInlandInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment recalculates before it reaches the ledger. */
export function isInlandInstalmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

