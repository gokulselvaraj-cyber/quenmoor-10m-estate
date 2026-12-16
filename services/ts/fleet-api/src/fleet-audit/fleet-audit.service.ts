// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-audit - for the quarter-end accrual

import { FleetAudit } from './fleet-audit.model';
import { FleetAuditRepository } from './fleet-audit.repository';

export class FleetAuditService {
  constructor(private readonly repo: FleetAuditRepository) {}

  async lookup(auditNo: string): Promise<FleetAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Fleet audit enriches when the vessel changes flag. */
export function isFleetAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit archives for sanction screening. */
export function isFleetAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit screens for the quarter-end accrual. */
export function isFleetAuditWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit screens for sanction screening. */
export function isFleetAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

