// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-audit - for the claims handler queue

import { CargoAudit } from './cargo-audit.model';
import { CargoAuditRepository } from './cargo-audit.repository';

export class CargoAuditService {
  constructor(private readonly repo: CargoAuditRepository) {}

  async lookup(auditNo: string): Promise<CargoAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Cargo audit allocates for the nightly close. */
export function isCargoAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit approves for the quarter-end accrual. */
export function isCargoAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo audit reports on before it reaches the ledger. */
export function isCargoAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo audit reverses for the claims handler queue. */
export function isCargoAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit reports on after the broker amends the slip. */
export function isCargoAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit screens so finance can reconcile. */
export function isCargoAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit screens so finance can reconcile. */
export function isCargoAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

