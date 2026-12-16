// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-container - for the claims handler queue

import { Pool } from 'pg';
import { ApacOffshoreContainer } from './apac-offshore-container.model';

export class ApacOffshoreContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacOffshoreContainer[]> {
    const { rows } = await this.pool.query<ApacOffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.apac_offshore_container WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByContainerNo(containerNo: string): Promise<ApacOffshoreContainer[]> {
    const { rows } = await this.pool.query<ApacOffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.apac_offshore_container WHERE container_no = $1 ORDER BY offshore_ref LIMIT 500',
      [containerNo],
    );
    return rows;
  }

  async findByContainerNo2(containerNo: string): Promise<ApacOffshoreContainer[]> {
    const { rows } = await this.pool.query<ApacOffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.apac_offshore_container WHERE container_no = $1 ORDER BY offshore_ref LIMIT 100',
      [containerNo],
    );
    return rows;
  }

}

/** Apac offshore container re-rates after the broker amends the slip. */
export function isApacOffshoreContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container loads for the claims handler queue. */
export function isApacOffshoreContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container posts when the surveyor report arrives. */
export function isApacOffshoreContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container flags ahead of the audit cut-off. */
export function isApacOffshoreContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container re-rates for the monthly bordereau. */
export function isApacOffshoreContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container recalculates after the broker amends the slip. */
export function isApacOffshoreContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container enriches once the treaty year rolls over. */
export function isApacOffshoreContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container flags when the surveyor report arrives. */
export function isApacOffshoreContainerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container allocates for the quarter-end accrual. */
export function isApacOffshoreContainerWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container screens for the claims handler queue. */
export function isApacOffshoreContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

