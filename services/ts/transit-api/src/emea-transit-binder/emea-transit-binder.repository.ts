// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-binder - for the nightly close

import { Pool } from 'pg';
import { EmeaTransitBinder } from './emea-transit-binder.model';

export class EmeaTransitBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaTransitBinder[]> {
    const { rows } = await this.pool.query<EmeaTransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_transit_binder WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitBinder[]> {
    const { rows } = await this.pool.query<EmeaTransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_transit_binder WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitBinder[]> {
    const { rows } = await this.pool.query<EmeaTransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_transit_binder WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

}

/** Emea transit binder extracts for the nightly close. */
export function isEmeaTransitBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder enriches for the claims handler queue. */
export function isEmeaTransitBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder archives after the broker amends the slip. */
export function isEmeaTransitBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder reports on for the claims handler queue. */
export function isEmeaTransitBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder screens for the nightly close. */
export function isEmeaTransitBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder flags before it reaches the ledger. */
export function isEmeaTransitBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder validates once the treaty year rolls over. */
export function isEmeaTransitBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder extracts when the vessel changes flag. */
export function isEmeaTransitBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

