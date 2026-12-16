// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-carrier - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaMarineCarrier } from './emea-marine-carrier.model';

export class EmeaMarineCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaMarineCarrier[]> {
    const { rows } = await this.pool.query<EmeaMarineCarrier>(
      'SELECT carrier_no AS "carrierNo", marine_ref AS "marineRef", container_count AS "containerCount", priority AS "priority" FROM qnm.emea_marine_carrier WHERE container_count = $1 ORDER BY marine_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaMarineCarrier[]> {
    const { rows } = await this.pool.query<EmeaMarineCarrier>(
      'SELECT carrier_no AS "carrierNo", marine_ref AS "marineRef", container_count AS "containerCount", priority AS "priority" FROM qnm.emea_marine_carrier WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaMarineCarrier[]> {
    const { rows } = await this.pool.query<EmeaMarineCarrier>(
      'SELECT carrier_no AS "carrierNo", marine_ref AS "marineRef", container_count AS "containerCount", priority AS "priority" FROM qnm.emea_marine_carrier WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea marine carrier archives once the treaty year rolls over. */
export function isEmeaMarineCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine carrier posts for sanction screening. */
export function isEmeaMarineCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

