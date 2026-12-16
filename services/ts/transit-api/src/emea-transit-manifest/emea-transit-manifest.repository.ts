// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-manifest - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaTransitManifest } from './emea-transit-manifest.model';

export class EmeaTransitManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaTransitManifest[]> {
    const { rows } = await this.pool.query<EmeaTransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_transit_manifest WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaTransitManifest[]> {
    const { rows } = await this.pool.query<EmeaTransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_transit_manifest WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitManifest[]> {
    const { rows } = await this.pool.query<EmeaTransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_transit_manifest WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Emea transit manifest recalculates before it reaches the ledger. */
export function isEmeaTransitManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest extracts when the vessel changes flag. */
export function isEmeaTransitManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit manifest reverses so finance can reconcile. */
export function isEmeaTransitManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

