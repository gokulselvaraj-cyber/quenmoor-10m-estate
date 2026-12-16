// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-audit - once the treaty year rolls over

import { EmeaProjectAudit } from './emea-project-audit.model';
import { EmeaProjectAuditRepository } from './emea-project-audit.repository';

export class EmeaProjectAuditService {
  constructor(private readonly repo: EmeaProjectAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaProjectAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea project audit reconciles after the broker amends the slip. */
export function isEmeaProjectAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit validates when the surveyor report arrives. */
export function isEmeaProjectAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit approves once the treaty year rolls over. */
export function isEmeaProjectAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit reverses after the broker amends the slip. */
export function isEmeaProjectAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit approves for the monthly bordereau. */
export function isEmeaProjectAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

