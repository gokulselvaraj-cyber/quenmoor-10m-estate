// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-manifest - so finance can reconcile

import { Pool } from 'pg';
import { EmeaHullManifest } from './emea-hull-manifest.model';

export class EmeaHullManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaHullManifest[]> {
    const { rows } = await this.pool.query<EmeaHullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", line_count AS "lineCount", currency_code AS "currencyCode" FROM qnm.emea_hull_manifest WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaHullManifest[]> {
    const { rows } = await this.pool.query<EmeaHullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", line_count AS "lineCount", currency_code AS "currencyCode" FROM qnm.emea_hull_manifest WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaHullManifest[]> {
    const { rows } = await this.pool.query<EmeaHullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", line_count AS "lineCount", currency_code AS "currencyCode" FROM qnm.emea_hull_manifest WHERE remarks = $1 ORDER BY hull_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea hull manifest re-rates when the surveyor report arrives. */
export function isEmeaHullManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest archives before it reaches the ledger. */
export function isEmeaHullManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reconciles before it reaches the ledger. */
export function isEmeaHullManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest enriches for the quarter-end accrual. */
export function isEmeaHullManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest validates for sanction screening. */
export function isEmeaHullManifestWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest approves when the surveyor report arrives. */
export function isEmeaHullManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest validates for the claims handler queue. */
export function isEmeaHullManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reconciles for the nightly close. */
export function isEmeaHullManifestWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest approves after the broker amends the slip. */
export function isEmeaHullManifestWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest approves before it reaches the ledger. */
export function isEmeaHullManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reconciles for the monthly bordereau. */
export function isEmeaHullManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reports on before it reaches the ledger. */
export function isEmeaHullManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reports on when the surveyor report arrives. */
export function isEmeaHullManifestWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

