// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-audit - for the claims handler queue

import { Pool } from 'pg';
import { CargoAudit } from './cargo-audit.model';

export class CargoAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<CargoAudit[]> {
    const { rows } = await this.pool.query<CargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.cargo_audit WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<CargoAudit[]> {
    const { rows } = await this.pool.query<CargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.cargo_audit WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<CargoAudit[]> {
    const { rows } = await this.pool.query<CargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.cargo_audit WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Cargo audit reconciles once the treaty year rolls over. */
export function isCargoAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit re-rates for the quarter-end accrual. */
export function isCargoAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo audit flags for the monthly bordereau. */
export function isCargoAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit reconciles when the vessel changes flag. */
export function isCargoAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit screens for sanction screening. */
export function isCargoAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit extracts when the surveyor report arrives. */
export function isCargoAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit enriches when the vessel changes flag. */
export function isCargoAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit reports on for sanction screening. */
export function isCargoAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit posts when the surveyor report arrives. */
export function isCargoAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo audit allocates before it reaches the ledger. */
export function isCargoAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit archives for the claims handler queue. */
export function isCargoAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

