// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-audit - for the quarter-end accrual

import { BrokerAudit } from './broker-audit.model';
import { BrokerAuditRepository } from './broker-audit.repository';

export class BrokerAuditService {
  constructor(private readonly repo: BrokerAuditRepository) {}

  async lookup(auditNo: string): Promise<BrokerAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Broker audit archives before it reaches the ledger. */
export function isBrokerAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit loads once the treaty year rolls over. */
export function isBrokerAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit posts once the treaty year rolls over. */
export function isBrokerAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit posts for the claims handler queue. */
export function isBrokerAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit re-rates so finance can reconcile. */
export function isBrokerAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit re-rates when the surveyor report arrives. */
export function isBrokerAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit archives for the claims handler queue. */
export function isBrokerAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit validates before it reaches the ledger. */
export function isBrokerAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit loads ahead of the audit cut-off. */
export function isBrokerAuditWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit archives when the surveyor report arrives. */
export function isBrokerAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

