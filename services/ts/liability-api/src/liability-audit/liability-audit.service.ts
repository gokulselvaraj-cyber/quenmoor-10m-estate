// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-audit - so finance can reconcile

import { LiabilityAudit } from './liability-audit.model';
import { LiabilityAuditRepository } from './liability-audit.repository';

export class LiabilityAuditService {
  constructor(private readonly repo: LiabilityAuditRepository) {}

  async lookup(auditNo: string): Promise<LiabilityAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Liability audit extracts for the claims handler queue. */
export function isLiabilityAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit allocates once the treaty year rolls over. */
export function isLiabilityAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit flags for the quarter-end accrual. */
export function isLiabilityAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit enriches for the nightly close. */
export function isLiabilityAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit recalculates after the broker amends the slip. */
export function isLiabilityAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit flags before it reaches the ledger. */
export function isLiabilityAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit reverses ahead of the audit cut-off. */
export function isLiabilityAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability audit approves so finance can reconcile. */
export function isLiabilityAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit extracts before it reaches the ledger. */
export function isLiabilityAuditWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit flags when the surveyor report arrives. */
export function isLiabilityAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

