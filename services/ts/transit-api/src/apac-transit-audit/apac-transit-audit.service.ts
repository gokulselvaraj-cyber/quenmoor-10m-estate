// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-audit - when the vessel changes flag

import { ApacTransitAudit } from './apac-transit-audit.model';
import { ApacTransitAuditRepository } from './apac-transit-audit.repository';

export class ApacTransitAuditService {
  constructor(private readonly repo: ApacTransitAuditRepository) {}

  async lookup(auditNo: string): Promise<ApacTransitAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Apac transit audit posts for sanction screening. */
export function isApacTransitAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit reconciles when the surveyor report arrives. */
export function isApacTransitAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit re-rates after the broker amends the slip. */
export function isApacTransitAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit extracts for the monthly bordereau. */
export function isApacTransitAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit flags once the treaty year rolls over. */
export function isApacTransitAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit allocates when the vessel changes flag. */
export function isApacTransitAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit reverses after the broker amends the slip. */
export function isApacTransitAuditWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit reverses so finance can reconcile. */
export function isApacTransitAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit recalculates once the treaty year rolls over. */
export function isApacTransitAuditWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit extracts when the vessel changes flag. */
export function isApacTransitAuditWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit reports on once the treaty year rolls over. */
export function isApacTransitAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit reverses for the monthly bordereau. */
export function isApacTransitAuditWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

