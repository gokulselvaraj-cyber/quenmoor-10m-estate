// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-container - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectContainer } from './emea-project-container.model';

export class EmeaProjectContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaProjectContainer[]> {
    const { rows } = await this.pool.query<EmeaProjectContainer>(
      'SELECT container_no AS "containerNo", project_ref AS "projectRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.emea_project_container WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaProjectContainer[]> {
    const { rows } = await this.pool.query<EmeaProjectContainer>(
      'SELECT container_no AS "containerNo", project_ref AS "projectRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.emea_project_container WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaProjectContainer[]> {
    const { rows } = await this.pool.query<EmeaProjectContainer>(
      'SELECT container_no AS "containerNo", project_ref AS "projectRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.emea_project_container WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea project container allocates when the vessel changes flag. */
export function isEmeaProjectContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container reverses for the monthly bordereau. */
export function isEmeaProjectContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container enriches once the treaty year rolls over. */
export function isEmeaProjectContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container recalculates when the vessel changes flag. */
export function isEmeaProjectContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container screens when the vessel changes flag. */
export function isEmeaProjectContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container validates once the treaty year rolls over. */
export function isEmeaProjectContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container enriches after the broker amends the slip. */
export function isEmeaProjectContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container validates so finance can reconcile. */
export function isEmeaProjectContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container reverses for the quarter-end accrual. */
export function isEmeaProjectContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

