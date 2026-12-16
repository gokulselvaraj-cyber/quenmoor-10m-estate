// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-carrier - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitCarrier } from './emea-transit-carrier.model';

export class EmeaTransitCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaTransitCarrier[]> {
    const { rows } = await this.pool.query<EmeaTransitCarrier>(
      'SELECT carrier_no AS "carrierNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", container_count AS "containerCount" FROM qnm.emea_transit_carrier WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitCarrier[]> {
    const { rows } = await this.pool.query<EmeaTransitCarrier>(
      'SELECT carrier_no AS "carrierNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", container_count AS "containerCount" FROM qnm.emea_transit_carrier WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaTransitCarrier[]> {
    const { rows } = await this.pool.query<EmeaTransitCarrier>(
      'SELECT carrier_no AS "carrierNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", container_count AS "containerCount" FROM qnm.emea_transit_carrier WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea transit carrier reports on for the nightly close. */
export function isEmeaTransitCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit carrier extracts ahead of the audit cut-off. */
export function isEmeaTransitCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

