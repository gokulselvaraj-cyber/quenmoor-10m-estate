// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-audit - for the monthly bordereau

import { MarineAudit } from './marine-audit.model';
import { MarineAuditRepository } from './marine-audit.repository';

export class MarineAuditService {
  constructor(private readonly repo: MarineAuditRepository) {}

  async lookup(auditNo: string): Promise<MarineAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Marine audit reverses for the nightly close. */
export function isMarineAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit posts before it reaches the ledger. */
export function isMarineAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit reports on before it reaches the ledger. */
export function isMarineAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine audit approves for the nightly close. */
export function isMarineAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit flags so finance can reconcile. */
export function isMarineAuditWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit enriches for the claims handler queue. */
export function isMarineAuditWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit loads when the surveyor report arrives. */
export function isMarineAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit archives for sanction screening. */
export function isMarineAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

