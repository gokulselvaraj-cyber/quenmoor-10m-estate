// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-container - for sanction screening

import { Pool } from 'pg';
import { ApacMarineContainer } from './apac-marine-container.model';

export class ApacMarineContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacMarineContainer[]> {
    const { rows } = await this.pool.query<ApacMarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.apac_marine_container WHERE effective_date = $1 ORDER BY marine_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacMarineContainer[]> {
    const { rows } = await this.pool.query<ApacMarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.apac_marine_container WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacMarineContainer[]> {
    const { rows } = await this.pool.query<ApacMarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.apac_marine_container WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac marine container archives for sanction screening. */
export function isApacMarineContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine container extracts so finance can reconcile. */
export function isApacMarineContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine container reverses ahead of the audit cut-off. */
export function isApacMarineContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine container validates for the claims handler queue. */
export function isApacMarineContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine container extracts ahead of the audit cut-off. */
export function isApacMarineContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine container extracts for the claims handler queue. */
export function isApacMarineContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine container extracts so finance can reconcile. */
export function isApacMarineContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine container enriches for the nightly close. */
export function isApacMarineContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

