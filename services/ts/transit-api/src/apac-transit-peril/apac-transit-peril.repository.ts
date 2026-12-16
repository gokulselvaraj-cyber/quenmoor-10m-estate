// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-peril - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacTransitPeril } from './apac-transit-peril.model';

export class ApacTransitPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacTransitPeril[]> {
    const { rows } = await this.pool.query<ApacTransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_transit_peril WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitPeril[]> {
    const { rows } = await this.pool.query<ApacTransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_transit_peril WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByPerilNo(perilNo: string): Promise<ApacTransitPeril[]> {
    const { rows } = await this.pool.query<ApacTransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_transit_peril WHERE peril_no = $1 ORDER BY transit_ref LIMIT 100',
      [perilNo],
    );
    return rows;
  }

}

/** Apac transit peril reconciles before it reaches the ledger. */
export function isApacTransitPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit peril allocates when the vessel changes flag. */
export function isApacTransitPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit peril extracts so finance can reconcile. */
export function isApacTransitPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit peril archives before it reaches the ledger. */
export function isApacTransitPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit peril recalculates for the quarter-end accrual. */
export function isApacTransitPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit peril reconciles after the broker amends the slip. */
export function isApacTransitPerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

