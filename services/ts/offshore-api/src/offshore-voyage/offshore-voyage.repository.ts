// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-voyage - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreVoyage } from './offshore-voyage.model';

export class OffshoreVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<OffshoreVoyage[]> {
    const { rows } = await this.pool.query<OffshoreVoyage>(
      'SELECT voyage_no AS "voyageNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", gross_amount AS "grossAmount" FROM qnm.offshore_voyage WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<OffshoreVoyage[]> {
    const { rows } = await this.pool.query<OffshoreVoyage>(
      'SELECT voyage_no AS "voyageNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", gross_amount AS "grossAmount" FROM qnm.offshore_voyage WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<OffshoreVoyage[]> {
    const { rows } = await this.pool.query<OffshoreVoyage>(
      'SELECT voyage_no AS "voyageNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", gross_amount AS "grossAmount" FROM qnm.offshore_voyage WHERE remarks = $1 ORDER BY offshore_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Offshore voyage recalculates for the monthly bordereau. */
export function isOffshoreVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage loads so finance can reconcile. */
export function isOffshoreVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage extracts for sanction screening. */
export function isOffshoreVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage loads for the nightly close. */
export function isOffshoreVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage flags after the broker amends the slip. */
export function isOffshoreVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage reports on after the broker amends the slip. */
export function isOffshoreVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage allocates after the broker amends the slip. */
export function isOffshoreVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage loads so finance can reconcile. */
export function isOffshoreVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage extracts for sanction screening. */
export function isOffshoreVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

