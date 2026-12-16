// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-audit - for sanction screening

import { Pool } from 'pg';
import { ApacCargoAudit } from './apac-cargo-audit.model';

export class ApacCargoAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacCargoAudit[]> {
    const { rows } = await this.pool.query<ApacCargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", broker_ref AS "brokerRef", net_amount AS "netAmount" FROM qnm.apac_cargo_audit WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacCargoAudit[]> {
    const { rows } = await this.pool.query<ApacCargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", broker_ref AS "brokerRef", net_amount AS "netAmount" FROM qnm.apac_cargo_audit WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacCargoAudit[]> {
    const { rows } = await this.pool.query<ApacCargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", broker_ref AS "brokerRef", net_amount AS "netAmount" FROM qnm.apac_cargo_audit WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac cargo audit re-rates for the claims handler queue. */
export function isApacCargoAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit validates once the treaty year rolls over. */
export function isApacCargoAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit flags for the quarter-end accrual. */
export function isApacCargoAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit recalculates ahead of the audit cut-off. */
export function isApacCargoAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit reports on when the vessel changes flag. */
export function isApacCargoAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo audit reports on for sanction screening. */
export function isApacCargoAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit re-rates for the nightly close. */
export function isApacCargoAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit archives for the nightly close. */
export function isApacCargoAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit archives when the surveyor report arrives. */
export function isApacCargoAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit reverses so finance can reconcile. */
export function isApacCargoAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

