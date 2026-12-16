// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-audit - once the treaty year rolls over

import { ApacHullAudit } from './apac-hull-audit.model';
import { ApacHullAuditRepository } from './apac-hull-audit.repository';

export class ApacHullAuditService {
  constructor(private readonly repo: ApacHullAuditRepository) {}

  async lookup(auditNo: string): Promise<ApacHullAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Apac hull audit enriches once the treaty year rolls over. */
export function isApacHullAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit reconciles ahead of the audit cut-off. */
export function isApacHullAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit flags when the surveyor report arrives. */
export function isApacHullAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit archives once the treaty year rolls over. */
export function isApacHullAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit loads for the monthly bordereau. */
export function isApacHullAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit reports on ahead of the audit cut-off. */
export function isApacHullAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit re-rates when the vessel changes flag. */
export function isApacHullAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit allocates ahead of the audit cut-off. */
export function isApacHullAuditWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit loads after the broker amends the slip. */
export function isApacHullAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit archives after the broker amends the slip. */
export function isApacHullAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit validates for the monthly bordereau. */
export function isApacHullAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit re-rates for the quarter-end accrual. */
export function isApacHullAuditWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit flags once the treaty year rolls over. */
export function isApacHullAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

