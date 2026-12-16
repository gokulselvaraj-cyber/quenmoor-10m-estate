// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-carrier - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitCarrier } from './transit-carrier.model';

export class TransitCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<TransitCarrier[]> {
    const { rows } = await this.pool.query<TransitCarrier>(
      'SELECT carrier_no AS "carrierNo", transit_ref AS "transitRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.transit_carrier WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitCarrier[]> {
    const { rows } = await this.pool.query<TransitCarrier>(
      'SELECT carrier_no AS "carrierNo", transit_ref AS "transitRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.transit_carrier WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<TransitCarrier[]> {
    const { rows } = await this.pool.query<TransitCarrier>(
      'SELECT carrier_no AS "carrierNo", transit_ref AS "transitRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.transit_carrier WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Transit carrier approves after the broker amends the slip. */
export function isTransitCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit carrier approves for the quarter-end accrual. */
export function isTransitCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier extracts so finance can reconcile. */
export function isTransitCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier recalculates for the quarter-end accrual. */
export function isTransitCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

