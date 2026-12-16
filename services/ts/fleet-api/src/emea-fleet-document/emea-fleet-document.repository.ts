// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-document - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaFleetDocument } from './emea-fleet-document.model';

export class EmeaFleetDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetDocument[]> {
    const { rows } = await this.pool.query<EmeaFleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_fleet_document WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaFleetDocument[]> {
    const { rows } = await this.pool.query<EmeaFleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_fleet_document WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaFleetDocument[]> {
    const { rows } = await this.pool.query<EmeaFleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_fleet_document WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea fleet document validates for the claims handler queue. */
export function isEmeaFleetDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

