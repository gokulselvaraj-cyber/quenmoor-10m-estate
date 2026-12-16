// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-endorsement - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaFleetEndorsement } from './emea-fleet-endorsement.model';

export class EmeaFleetEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaFleetEndorsement[]> {
    const { rows } = await this.pool.query<EmeaFleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.emea_fleet_endorsement WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaFleetEndorsement[]> {
    const { rows } = await this.pool.query<EmeaFleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.emea_fleet_endorsement WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaFleetEndorsement[]> {
    const { rows } = await this.pool.query<EmeaFleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.emea_fleet_endorsement WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea fleet endorsement validates for the monthly bordereau. */
export function isEmeaFleetEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement posts ahead of the audit cut-off. */
export function isEmeaFleetEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

