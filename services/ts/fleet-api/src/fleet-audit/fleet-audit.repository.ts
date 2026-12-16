// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-audit - when the vessel changes flag

import { Pool } from 'pg';
import { FleetAudit } from './fleet-audit.model';

export class FleetAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetAudit[]> {
    const { rows } = await this.pool.query<FleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.fleet_audit WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<FleetAudit[]> {
    const { rows } = await this.pool.query<FleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.fleet_audit WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<FleetAudit[]> {
    const { rows } = await this.pool.query<FleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.fleet_audit WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Fleet audit validates for the quarter-end accrual. */
export function isFleetAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit reconciles when the surveyor report arrives. */
export function isFleetAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit reconciles for the monthly bordereau. */
export function isFleetAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit enriches when the surveyor report arrives. */
export function isFleetAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit posts for sanction screening. */
export function isFleetAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit recalculates so finance can reconcile. */
export function isFleetAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit loads so finance can reconcile. */
export function isFleetAuditWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit approves for the claims handler queue. */
export function isFleetAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit recalculates for sanction screening. */
export function isFleetAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit extracts for sanction screening. */
export function isFleetAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit loads ahead of the audit cut-off. */
export function isFleetAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit screens so finance can reconcile. */
export function isFleetAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

