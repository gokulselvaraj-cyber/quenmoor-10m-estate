// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-manifest - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineManifest } from './emea-marine-manifest.model';

export class EmeaMarineManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaMarineManifest[]> {
    const { rows } = await this.pool.query<EmeaMarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.emea_marine_manifest WHERE remarks = $1 ORDER BY marine_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<EmeaMarineManifest[]> {
    const { rows } = await this.pool.query<EmeaMarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.emea_marine_manifest WHERE remarks = $1 ORDER BY marine_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaMarineManifest[]> {
    const { rows } = await this.pool.query<EmeaMarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.emea_marine_manifest WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea marine manifest re-rates when the surveyor report arrives. */
export function isEmeaMarineManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest posts before it reaches the ledger. */
export function isEmeaMarineManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest reports on when the vessel changes flag. */
export function isEmeaMarineManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest allocates after the broker amends the slip. */
export function isEmeaMarineManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest allocates when the vessel changes flag. */
export function isEmeaMarineManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest recalculates for the quarter-end accrual. */
export function isEmeaMarineManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest approves when the surveyor report arrives. */
export function isEmeaMarineManifestWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest posts once the treaty year rolls over. */
export function isEmeaMarineManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest loads when the surveyor report arrives. */
export function isEmeaMarineManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest allocates when the vessel changes flag. */
export function isEmeaMarineManifestWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest screens after the broker amends the slip. */
export function isEmeaMarineManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest validates when the vessel changes flag. */
export function isEmeaMarineManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

