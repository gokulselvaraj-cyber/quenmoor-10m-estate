// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-audit - once the treaty year rolls over

import { Pool } from 'pg';
import { MarineAudit } from './marine-audit.model';

export class MarineAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<MarineAudit[]> {
    const { rows } = await this.pool.query<MarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", vessel_name AS "vesselName", port_of_loading AS "portOfLoading" FROM qnm.marine_audit WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByAuditNo(auditNo: string): Promise<MarineAudit[]> {
    const { rows } = await this.pool.query<MarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", vessel_name AS "vesselName", port_of_loading AS "portOfLoading" FROM qnm.marine_audit WHERE audit_no = $1 ORDER BY marine_ref LIMIT 100',
      [auditNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<MarineAudit[]> {
    const { rows } = await this.pool.query<MarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", vessel_name AS "vesselName", port_of_loading AS "portOfLoading" FROM qnm.marine_audit WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Marine audit reports on for the nightly close. */
export function isMarineAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit approves when the vessel changes flag. */
export function isMarineAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit loads once the treaty year rolls over. */
export function isMarineAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine audit recalculates for the claims handler queue. */
export function isMarineAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit extracts before it reaches the ledger. */
export function isMarineAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit reconciles for the claims handler queue. */
export function isMarineAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit flags when the surveyor report arrives. */
export function isMarineAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit allocates when the surveyor report arrives. */
export function isMarineAuditWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit validates so finance can reconcile. */
export function isMarineAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine audit approves for the nightly close. */
export function isMarineAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit re-rates when the vessel changes flag. */
export function isMarineAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit extracts for sanction screening. */
export function isMarineAuditWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit loads when the vessel changes flag. */
export function isMarineAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

