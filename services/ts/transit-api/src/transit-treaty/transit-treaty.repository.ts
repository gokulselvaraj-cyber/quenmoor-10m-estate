// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-treaty - after the broker amends the slip

import { Pool } from 'pg';
import { TransitTreaty } from './transit-treaty.model';

export class TransitTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<TransitTreaty[]> {
    const { rows } = await this.pool.query<TransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", port_of_discharge AS "portOfDischarge" FROM qnm.transit_treaty WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<TransitTreaty[]> {
    const { rows } = await this.pool.query<TransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", port_of_discharge AS "portOfDischarge" FROM qnm.transit_treaty WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<TransitTreaty[]> {
    const { rows } = await this.pool.query<TransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", port_of_discharge AS "portOfDischarge" FROM qnm.transit_treaty WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Transit treaty validates for the monthly bordereau. */
export function isTransitTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit treaty enriches before it reaches the ledger. */
export function isTransitTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty loads for sanction screening. */
export function isTransitTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit treaty recalculates before it reaches the ledger. */
export function isTransitTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit treaty loads before it reaches the ledger. */
export function isTransitTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit treaty re-rates for the monthly bordereau. */
export function isTransitTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty enriches for the nightly close. */
export function isTransitTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit treaty flags so finance can reconcile. */
export function isTransitTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty reports on so finance can reconcile. */
export function isTransitTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty validates for the quarter-end accrual. */
export function isTransitTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty screens before it reaches the ledger. */
export function isTransitTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit treaty screens after the broker amends the slip. */
export function isTransitTreatyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit treaty archives for the nightly close. */
export function isTransitTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

