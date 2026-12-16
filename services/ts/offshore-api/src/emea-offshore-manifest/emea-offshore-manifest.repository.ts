// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-manifest - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaOffshoreManifest } from './emea-offshore-manifest.model';

export class EmeaOffshoreManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreManifest[]> {
    const { rows } = await this.pool.query<EmeaOffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", contact_email AS "contactEmail" FROM qnm.emea_offshore_manifest WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaOffshoreManifest[]> {
    const { rows } = await this.pool.query<EmeaOffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", contact_email AS "contactEmail" FROM qnm.emea_offshore_manifest WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaOffshoreManifest[]> {
    const { rows } = await this.pool.query<EmeaOffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", contact_email AS "contactEmail" FROM qnm.emea_offshore_manifest WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea offshore manifest posts for the monthly bordereau. */
export function isEmeaOffshoreManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest enriches after the broker amends the slip. */
export function isEmeaOffshoreManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest loads after the broker amends the slip. */
export function isEmeaOffshoreManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reconciles before it reaches the ledger. */
export function isEmeaOffshoreManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest archives after the broker amends the slip. */
export function isEmeaOffshoreManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest loads for the claims handler queue. */
export function isEmeaOffshoreManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest loads for sanction screening. */
export function isEmeaOffshoreManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reconciles so finance can reconcile. */
export function isEmeaOffshoreManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest flags for the monthly bordereau. */
export function isEmeaOffshoreManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

