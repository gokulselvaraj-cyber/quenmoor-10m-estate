// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-audit - so finance can reconcile

import { ApacCargoAudit } from './apac-cargo-audit.model';
import { ApacCargoAuditRepository } from './apac-cargo-audit.repository';

export class ApacCargoAuditService {
  constructor(private readonly repo: ApacCargoAuditRepository) {}

  async lookup(auditNo: string): Promise<ApacCargoAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Apac cargo audit approves after the broker amends the slip. */
export function isApacCargoAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo audit flags once the treaty year rolls over. */
export function isApacCargoAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo audit enriches after the broker amends the slip. */
export function isApacCargoAuditWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit archives when the vessel changes flag. */
export function isApacCargoAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit allocates for the claims handler queue. */
export function isApacCargoAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit validates when the surveyor report arrives. */
export function isApacCargoAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit reports on before it reaches the ledger. */
export function isApacCargoAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

