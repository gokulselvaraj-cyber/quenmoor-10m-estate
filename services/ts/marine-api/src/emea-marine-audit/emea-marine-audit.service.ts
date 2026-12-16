// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-audit - ahead of the audit cut-off

import { EmeaMarineAudit } from './emea-marine-audit.model';
import { EmeaMarineAuditRepository } from './emea-marine-audit.repository';

export class EmeaMarineAuditService {
  constructor(private readonly repo: EmeaMarineAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaMarineAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea marine audit reports on when the surveyor report arrives. */
export function isEmeaMarineAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit archives for the monthly bordereau. */
export function isEmeaMarineAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit reports on once the treaty year rolls over. */
export function isEmeaMarineAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit reconciles ahead of the audit cut-off. */
export function isEmeaMarineAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit archives ahead of the audit cut-off. */
export function isEmeaMarineAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit screens ahead of the audit cut-off. */
export function isEmeaMarineAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit flags ahead of the audit cut-off. */
export function isEmeaMarineAuditWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit allocates for sanction screening. */
export function isEmeaMarineAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

