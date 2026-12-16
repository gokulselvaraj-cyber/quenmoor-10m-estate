// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-salvage - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineSalvage } from './marine-salvage.model';

export class MarineSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<MarineSalvage[]> {
    const { rows } = await this.pool.query<MarineSalvage>(
      'SELECT salvage_no AS "salvageNo", marine_ref AS "marineRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.marine_salvage WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<MarineSalvage[]> {
    const { rows } = await this.pool.query<MarineSalvage>(
      'SELECT salvage_no AS "salvageNo", marine_ref AS "marineRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.marine_salvage WHERE country_code = $1 ORDER BY marine_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findBySalvageNo(salvageNo: string): Promise<MarineSalvage[]> {
    const { rows } = await this.pool.query<MarineSalvage>(
      'SELECT salvage_no AS "salvageNo", marine_ref AS "marineRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.marine_salvage WHERE salvage_no = $1 ORDER BY marine_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

}

/** Marine salvage reverses once the treaty year rolls over. */
export function isMarineSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage reconciles when the surveyor report arrives. */
export function isMarineSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage reports on so finance can reconcile. */
export function isMarineSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage loads after the broker amends the slip. */
export function isMarineSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage recalculates before it reaches the ledger. */
export function isMarineSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine salvage flags for the quarter-end accrual. */
export function isMarineSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine salvage posts for sanction screening. */
export function isMarineSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage recalculates for the claims handler queue. */
export function isMarineSalvageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage archives before it reaches the ledger. */
export function isMarineSalvageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage screens when the surveyor report arrives. */
export function isMarineSalvageWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

