// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-endorsement - for sanction screening

import { Pool } from 'pg';
import { InlandEndorsement } from './inland-endorsement.model';

export class InlandEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<InlandEndorsement[]> {
    const { rows } = await this.pool.query<InlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.inland_endorsement WHERE container_count = $1 ORDER BY inland_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<InlandEndorsement[]> {
    const { rows } = await this.pool.query<InlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.inland_endorsement WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<InlandEndorsement[]> {
    const { rows } = await this.pool.query<InlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.inland_endorsement WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Inland endorsement enriches ahead of the audit cut-off. */
export function isInlandEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement allocates ahead of the audit cut-off. */
export function isInlandEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement approves when the surveyor report arrives. */
export function isInlandEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

