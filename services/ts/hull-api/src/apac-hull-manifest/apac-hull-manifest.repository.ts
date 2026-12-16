// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-manifest - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullManifest } from './apac-hull-manifest.model';

export class ApacHullManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacHullManifest[]> {
    const { rows } = await this.pool.query<ApacHullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", container_count AS "containerCount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_hull_manifest WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacHullManifest[]> {
    const { rows } = await this.pool.query<ApacHullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", container_count AS "containerCount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_hull_manifest WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacHullManifest[]> {
    const { rows } = await this.pool.query<ApacHullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", container_count AS "containerCount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_hull_manifest WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac hull manifest posts after the broker amends the slip. */
export function isApacHullManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest enriches when the vessel changes flag. */
export function isApacHullManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull manifest reconciles ahead of the audit cut-off. */
export function isApacHullManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull manifest screens before it reaches the ledger. */
export function isApacHullManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

