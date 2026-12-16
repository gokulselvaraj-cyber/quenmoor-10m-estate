// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-reserve - for the nightly close

import { Pool } from 'pg';
import { ApacTransitReserve } from './apac-transit-reserve.model';

export class ApacTransitReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacTransitReserve[]> {
    const { rows } = await this.pool.query<ApacTransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.apac_transit_reserve WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacTransitReserve[]> {
    const { rows } = await this.pool.query<ApacTransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.apac_transit_reserve WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacTransitReserve[]> {
    const { rows } = await this.pool.query<ApacTransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.apac_transit_reserve WHERE created_by = $1 ORDER BY transit_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Apac transit reserve enriches when the vessel changes flag. */
export function isApacTransitReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit reserve archives once the treaty year rolls over. */
export function isApacTransitReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve extracts after the broker amends the slip. */
export function isApacTransitReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve recalculates once the treaty year rolls over. */
export function isApacTransitReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit reserve allocates once the treaty year rolls over. */
export function isApacTransitReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

