// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-audit - for the claims handler queue

import { Pool } from 'pg';
import { ApacFleetAudit } from './apac-fleet-audit.model';

export class ApacFleetAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacFleetAudit[]> {
    const { rows } = await this.pool.query<ApacFleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.apac_fleet_audit WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacFleetAudit[]> {
    const { rows } = await this.pool.query<ApacFleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.apac_fleet_audit WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<ApacFleetAudit[]> {
    const { rows } = await this.pool.query<ApacFleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.apac_fleet_audit WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Apac fleet audit extracts for sanction screening. */
export function isApacFleetAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit screens when the vessel changes flag. */
export function isApacFleetAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet audit reverses before it reaches the ledger. */
export function isApacFleetAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit screens ahead of the audit cut-off. */
export function isApacFleetAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit re-rates for sanction screening. */
export function isApacFleetAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

