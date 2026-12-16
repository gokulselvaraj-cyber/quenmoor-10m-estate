// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-manifest - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerManifest } from './broker-manifest.model';

export class BrokerManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<BrokerManifest[]> {
    const { rows } = await this.pool.query<BrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.broker_manifest WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<BrokerManifest[]> {
    const { rows } = await this.pool.query<BrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.broker_manifest WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<BrokerManifest[]> {
    const { rows } = await this.pool.query<BrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.broker_manifest WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Broker manifest enriches for the quarter-end accrual. */
export function isBrokerManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

