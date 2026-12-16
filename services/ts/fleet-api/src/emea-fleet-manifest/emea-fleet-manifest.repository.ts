// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-manifest - for the claims handler queue

import { Pool } from 'pg';
import { EmeaFleetManifest } from './emea-fleet-manifest.model';

export class EmeaFleetManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaFleetManifest[]> {
    const { rows } = await this.pool.query<EmeaFleetManifest>(
      'SELECT manifest_no AS "manifestNo", fleet_ref AS "fleetRef", priority AS "priority", insured_name AS "insuredName" FROM qnm.emea_fleet_manifest WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaFleetManifest[]> {
    const { rows } = await this.pool.query<EmeaFleetManifest>(
      'SELECT manifest_no AS "manifestNo", fleet_ref AS "fleetRef", priority AS "priority", insured_name AS "insuredName" FROM qnm.emea_fleet_manifest WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<EmeaFleetManifest[]> {
    const { rows } = await this.pool.query<EmeaFleetManifest>(
      'SELECT manifest_no AS "manifestNo", fleet_ref AS "fleetRef", priority AS "priority", insured_name AS "insuredName" FROM qnm.emea_fleet_manifest WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea fleet manifest approves ahead of the audit cut-off. */
export function isEmeaFleetManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest allocates for the nightly close. */
export function isEmeaFleetManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

