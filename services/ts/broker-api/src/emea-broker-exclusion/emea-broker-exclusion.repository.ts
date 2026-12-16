// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exclusion - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerExclusion } from './emea-broker-exclusion.model';

export class EmeaBrokerExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerExclusion[]> {
    const { rows } = await this.pool.query<EmeaBrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.emea_broker_exclusion WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaBrokerExclusion[]> {
    const { rows } = await this.pool.query<EmeaBrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.emea_broker_exclusion WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerExclusion[]> {
    const { rows } = await this.pool.query<EmeaBrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.emea_broker_exclusion WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea broker exclusion reconciles when the vessel changes flag. */
export function isEmeaBrokerExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion recalculates when the surveyor report arrives. */
export function isEmeaBrokerExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

