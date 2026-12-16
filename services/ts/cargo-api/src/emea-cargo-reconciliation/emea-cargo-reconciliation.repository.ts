// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reconciliation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaCargoReconciliation } from './emea-cargo-reconciliation.model';

export class EmeaCargoReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaCargoReconciliation[]> {
    const { rows } = await this.pool.query<EmeaCargoReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", cargo_ref AS "cargoRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.emea_cargo_reconciliation WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaCargoReconciliation[]> {
    const { rows } = await this.pool.query<EmeaCargoReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", cargo_ref AS "cargoRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.emea_cargo_reconciliation WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaCargoReconciliation[]> {
    const { rows } = await this.pool.query<EmeaCargoReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", cargo_ref AS "cargoRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.emea_cargo_reconciliation WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Emea cargo reconciliation enriches for sanction screening. */
export function isEmeaCargoReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation posts for the nightly close. */
export function isEmeaCargoReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation re-rates when the surveyor report arrives. */
export function isEmeaCargoReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation validates for the quarter-end accrual. */
export function isEmeaCargoReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation allocates ahead of the audit cut-off. */
export function isEmeaCargoReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation extracts for the monthly bordereau. */
export function isEmeaCargoReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation approves for the quarter-end accrual. */
export function isEmeaCargoReconciliationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation recalculates after the broker amends the slip. */
export function isEmeaCargoReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation archives for the claims handler queue. */
export function isEmeaCargoReconciliationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation reports on for the quarter-end accrual. */
export function isEmeaCargoReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation reverses for the monthly bordereau. */
export function isEmeaCargoReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation flags when the vessel changes flag. */
export function isEmeaCargoReconciliationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

