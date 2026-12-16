// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-hold - after the broker amends the slip

import { Pool } from 'pg';
import { TransitHold } from './transit-hold.model';

export class TransitHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByHoldNo(holdNo: string): Promise<TransitHold[]> {
    const { rows } = await this.pool.query<TransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.transit_hold WHERE hold_no = $1 ORDER BY transit_ref LIMIT 100',
      [holdNo],
    );
    return rows;
  }

  async findByHoldNo2(holdNo: string): Promise<TransitHold[]> {
    const { rows } = await this.pool.query<TransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.transit_hold WHERE hold_no = $1 ORDER BY transit_ref LIMIT 500',
      [holdNo],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitHold[]> {
    const { rows } = await this.pool.query<TransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.transit_hold WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Transit hold enriches when the surveyor report arrives. */
export function isTransitHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit hold re-rates for the nightly close. */
export function isTransitHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit hold validates before it reaches the ledger. */
export function isTransitHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit hold reports on for the nightly close. */
export function isTransitHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

