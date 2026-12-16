// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-audit - for sanction screening

import { ApacProjectAudit } from './apac-project-audit.model';
import { ApacProjectAuditRepository } from './apac-project-audit.repository';

export class ApacProjectAuditService {
  constructor(private readonly repo: ApacProjectAuditRepository) {}

  async lookup(auditNo: string): Promise<ApacProjectAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Apac project audit flags before it reaches the ledger. */
export function isApacProjectAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project audit re-rates after the broker amends the slip. */
export function isApacProjectAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project audit reports on when the vessel changes flag. */
export function isApacProjectAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit extracts before it reaches the ledger. */
export function isApacProjectAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project audit posts after the broker amends the slip. */
export function isApacProjectAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

