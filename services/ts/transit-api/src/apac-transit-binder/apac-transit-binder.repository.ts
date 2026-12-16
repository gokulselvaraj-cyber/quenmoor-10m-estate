// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-binder - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacTransitBinder } from './apac-transit-binder.model';

export class ApacTransitBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacTransitBinder[]> {
    const { rows } = await this.pool.query<ApacTransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.apac_transit_binder WHERE container_count = $1 ORDER BY transit_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacTransitBinder[]> {
    const { rows } = await this.pool.query<ApacTransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.apac_transit_binder WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacTransitBinder[]> {
    const { rows } = await this.pool.query<ApacTransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.apac_transit_binder WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Apac transit binder loads when the surveyor report arrives. */
export function isApacTransitBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit binder loads once the treaty year rolls over. */
export function isApacTransitBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit binder posts for the monthly bordereau. */
export function isApacTransitBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

