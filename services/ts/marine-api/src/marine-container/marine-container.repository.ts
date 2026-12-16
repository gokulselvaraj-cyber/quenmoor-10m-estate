// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-container - so finance can reconcile

import { Pool } from 'pg';
import { MarineContainer } from './marine-container.model';

export class MarineContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerNo(containerNo: string): Promise<MarineContainer[]> {
    const { rows } = await this.pool.query<MarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.marine_container WHERE container_no = $1 ORDER BY marine_ref LIMIT 500',
      [containerNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<MarineContainer[]> {
    const { rows } = await this.pool.query<MarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.marine_container WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByContainerNo2(containerNo: string): Promise<MarineContainer[]> {
    const { rows } = await this.pool.query<MarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.marine_container WHERE container_no = $1 ORDER BY marine_ref LIMIT 500',
      [containerNo],
    );
    return rows;
  }

}

/** Marine container loads for the claims handler queue. */
export function isMarineContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container posts when the vessel changes flag. */
export function isMarineContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container recalculates when the vessel changes flag. */
export function isMarineContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container approves so finance can reconcile. */
export function isMarineContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container re-rates for sanction screening. */
export function isMarineContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container enriches for the monthly bordereau. */
export function isMarineContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container validates before it reaches the ledger. */
export function isMarineContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container validates after the broker amends the slip. */
export function isMarineContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

