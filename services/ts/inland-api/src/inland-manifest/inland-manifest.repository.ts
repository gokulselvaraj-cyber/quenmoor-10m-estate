// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-manifest - for the quarter-end accrual

import { Pool } from 'pg';
import { InlandManifest } from './inland-manifest.model';

export class InlandManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<InlandManifest[]> {
    const { rows } = await this.pool.query<InlandManifest>(
      'SELECT manifest_no AS "manifestNo", inland_ref AS "inlandRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.inland_manifest WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<InlandManifest[]> {
    const { rows } = await this.pool.query<InlandManifest>(
      'SELECT manifest_no AS "manifestNo", inland_ref AS "inlandRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.inland_manifest WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<InlandManifest[]> {
    const { rows } = await this.pool.query<InlandManifest>(
      'SELECT manifest_no AS "manifestNo", inland_ref AS "inlandRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.inland_manifest WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Inland manifest screens for the nightly close. */
export function isInlandManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland manifest loads when the surveyor report arrives. */
export function isInlandManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest archives for the quarter-end accrual. */
export function isInlandManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest reverses after the broker amends the slip. */
export function isInlandManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest reports on for the monthly bordereau. */
export function isInlandManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland manifest reports on so finance can reconcile. */
export function isInlandManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest allocates when the vessel changes flag. */
export function isInlandManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest loads when the surveyor report arrives. */
export function isInlandManifestWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

