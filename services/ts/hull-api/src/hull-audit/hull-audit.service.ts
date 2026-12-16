// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-audit - for the nightly close

import { HullAudit } from './hull-audit.model';
import { HullAuditRepository } from './hull-audit.repository';

export class HullAuditService {
  constructor(private readonly repo: HullAuditRepository) {}

  async lookup(auditNo: string): Promise<HullAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Hull audit reverses for the nightly close. */
export function isHullAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull audit re-rates for the quarter-end accrual. */
export function isHullAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull audit reverses after the broker amends the slip. */
export function isHullAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull audit enriches so finance can reconcile. */
export function isHullAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull audit archives when the vessel changes flag. */
export function isHullAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull audit re-rates ahead of the audit cut-off. */
export function isHullAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

