// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-manifest - for the nightly close

import { Pool } from 'pg';
import { TransitManifest } from './transit-manifest.model';

export class TransitManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<TransitManifest[]> {
    const { rows } = await this.pool.query<TransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.transit_manifest WHERE container_count = $1 ORDER BY transit_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<TransitManifest[]> {
    const { rows } = await this.pool.query<TransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.transit_manifest WHERE manifest_no = $1 ORDER BY transit_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitManifest[]> {
    const { rows } = await this.pool.query<TransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.transit_manifest WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Transit manifest posts when the surveyor report arrives. */
export function isTransitManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit manifest allocates ahead of the audit cut-off. */
export function isTransitManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit manifest reports on so finance can reconcile. */
export function isTransitManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit manifest posts once the treaty year rolls over. */
export function isTransitManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit manifest posts for the nightly close. */
export function isTransitManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit manifest enriches so finance can reconcile. */
export function isTransitManifestWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit manifest allocates for the quarter-end accrual. */
export function isTransitManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit manifest loads when the surveyor report arrives. */
export function isTransitManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit manifest re-rates so finance can reconcile. */
export function isTransitManifestWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit manifest allocates before it reaches the ledger. */
export function isTransitManifestWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit manifest allocates when the surveyor report arrives. */
export function isTransitManifestWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit manifest validates when the vessel changes flag. */
export function isTransitManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

