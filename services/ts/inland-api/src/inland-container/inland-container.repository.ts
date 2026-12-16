// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-container - for sanction screening

import { Pool } from 'pg';
import { InlandContainer } from './inland-container.model';

export class InlandContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<InlandContainer[]> {
    const { rows } = await this.pool.query<InlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.inland_container WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<InlandContainer[]> {
    const { rows } = await this.pool.query<InlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.inland_container WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandContainer[]> {
    const { rows } = await this.pool.query<InlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.inland_container WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Inland container extracts for sanction screening. */
export function isInlandContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland container approves so finance can reconcile. */
export function isInlandContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland container reconciles for the quarter-end accrual. */
export function isInlandContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland container reverses for sanction screening. */
export function isInlandContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland container re-rates so finance can reconcile. */
export function isInlandContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

