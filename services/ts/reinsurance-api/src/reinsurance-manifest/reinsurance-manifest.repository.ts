// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-manifest - before it reaches the ledger

import { Pool } from 'pg';
import { ReinsuranceManifest } from './reinsurance-manifest.model';

export class ReinsuranceManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ReinsuranceManifest[]> {
    const { rows } = await this.pool.query<ReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", priority AS "priority" FROM qnm.reinsurance_manifest WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ReinsuranceManifest[]> {
    const { rows } = await this.pool.query<ReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", priority AS "priority" FROM qnm.reinsurance_manifest WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<ReinsuranceManifest[]> {
    const { rows } = await this.pool.query<ReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", priority AS "priority" FROM qnm.reinsurance_manifest WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Reinsurance manifest reports on when the vessel changes flag. */
export function isReinsuranceManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest reconciles so finance can reconcile. */
export function isReinsuranceManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest loads for the nightly close. */
export function isReinsuranceManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest enriches once the treaty year rolls over. */
export function isReinsuranceManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest screens for the quarter-end accrual. */
export function isReinsuranceManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest reconciles for the claims handler queue. */
export function isReinsuranceManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest recalculates for the quarter-end accrual. */
export function isReinsuranceManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest reverses so finance can reconcile. */
export function isReinsuranceManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest reports on once the treaty year rolls over. */
export function isReinsuranceManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest re-rates when the vessel changes flag. */
export function isReinsuranceManifestWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest allocates when the vessel changes flag. */
export function isReinsuranceManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

