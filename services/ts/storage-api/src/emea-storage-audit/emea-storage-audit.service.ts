// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-audit - when the surveyor report arrives

import { EmeaStorageAudit } from './emea-storage-audit.model';
import { EmeaStorageAuditRepository } from './emea-storage-audit.repository';

export class EmeaStorageAuditService {
  constructor(private readonly repo: EmeaStorageAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaStorageAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea storage audit extracts when the vessel changes flag. */
export function isEmeaStorageAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit loads when the surveyor report arrives. */
export function isEmeaStorageAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit archives for sanction screening. */
export function isEmeaStorageAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit approves before it reaches the ledger. */
export function isEmeaStorageAuditWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit extracts for sanction screening. */
export function isEmeaStorageAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit reports on so finance can reconcile. */
export function isEmeaStorageAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit approves for the quarter-end accrual. */
export function isEmeaStorageAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit enriches for the monthly bordereau. */
export function isEmeaStorageAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit allocates for the monthly bordereau. */
export function isEmeaStorageAuditWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit approves once the treaty year rolls over. */
export function isEmeaStorageAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit recalculates ahead of the audit cut-off. */
export function isEmeaStorageAuditWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

