// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-retrocession - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityRetrocession } from './apac-liability-retrocession.model';

export class ApacLiabilityRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacLiabilityRetrocession[]> {
    const { rows } = await this.pool.query<ApacLiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.apac_liability_retrocession WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacLiabilityRetrocession[]> {
    const { rows } = await this.pool.query<ApacLiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.apac_liability_retrocession WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityRetrocession[]> {
    const { rows } = await this.pool.query<ApacLiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.apac_liability_retrocession WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Apac liability retrocession extracts for sanction screening. */
export function isApacLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession extracts for the monthly bordereau. */
export function isApacLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

