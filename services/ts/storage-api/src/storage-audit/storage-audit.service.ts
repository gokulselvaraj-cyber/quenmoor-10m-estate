// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-audit - so finance can reconcile

import { StorageAudit } from './storage-audit.model';
import { StorageAuditRepository } from './storage-audit.repository';

export class StorageAuditService {
  constructor(private readonly repo: StorageAuditRepository) {}

  async lookup(auditNo: string): Promise<StorageAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Storage audit screens for the claims handler queue. */
export function isStorageAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage audit extracts before it reaches the ledger. */
export function isStorageAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit posts ahead of the audit cut-off. */
export function isStorageAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit extracts ahead of the audit cut-off. */
export function isStorageAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage audit recalculates for the quarter-end accrual. */
export function isStorageAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit flags for the monthly bordereau. */
export function isStorageAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit flags ahead of the audit cut-off. */
export function isStorageAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit reports on for the monthly bordereau. */
export function isStorageAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

