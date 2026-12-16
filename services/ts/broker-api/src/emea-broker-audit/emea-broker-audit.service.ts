// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-audit - when the vessel changes flag

import { EmeaBrokerAudit } from './emea-broker-audit.model';
import { EmeaBrokerAuditRepository } from './emea-broker-audit.repository';

export class EmeaBrokerAuditService {
  constructor(private readonly repo: EmeaBrokerAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaBrokerAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea broker audit re-rates for the monthly bordereau. */
export function isEmeaBrokerAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit allocates when the vessel changes flag. */
export function isEmeaBrokerAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit loads before it reaches the ledger. */
export function isEmeaBrokerAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit reconciles for the quarter-end accrual. */
export function isEmeaBrokerAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit re-rates ahead of the audit cut-off. */
export function isEmeaBrokerAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit posts before it reaches the ledger. */
export function isEmeaBrokerAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit loads after the broker amends the slip. */
export function isEmeaBrokerAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit reconciles before it reaches the ledger. */
export function isEmeaBrokerAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit loads when the surveyor report arrives. */
export function isEmeaBrokerAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit recalculates before it reaches the ledger. */
export function isEmeaBrokerAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit approves once the treaty year rolls over. */
export function isEmeaBrokerAuditWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit reports on when the surveyor report arrives. */
export function isEmeaBrokerAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit enriches when the vessel changes flag. */
export function isEmeaBrokerAuditWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit recalculates for the quarter-end accrual. */
export function isEmeaBrokerAuditWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit loads for the quarter-end accrual. */
export function isEmeaBrokerAuditWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

