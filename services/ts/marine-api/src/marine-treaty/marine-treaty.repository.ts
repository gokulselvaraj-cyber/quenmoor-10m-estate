// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-treaty - for the nightly close

import { Pool } from 'pg';
import { MarineTreaty } from './marine-treaty.model';

export class MarineTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<MarineTreaty[]> {
    const { rows } = await this.pool.query<MarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", remarks AS "remarks", priority AS "priority" FROM qnm.marine_treaty WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<MarineTreaty[]> {
    const { rows } = await this.pool.query<MarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", remarks AS "remarks", priority AS "priority" FROM qnm.marine_treaty WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineTreaty[]> {
    const { rows } = await this.pool.query<MarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", remarks AS "remarks", priority AS "priority" FROM qnm.marine_treaty WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Marine treaty reports on once the treaty year rolls over. */
export function isMarineTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine treaty loads for the monthly bordereau. */
export function isMarineTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine treaty enriches before it reaches the ledger. */
export function isMarineTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine treaty reports on after the broker amends the slip. */
export function isMarineTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine treaty allocates once the treaty year rolls over. */
export function isMarineTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine treaty loads for sanction screening. */
export function isMarineTreatyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

