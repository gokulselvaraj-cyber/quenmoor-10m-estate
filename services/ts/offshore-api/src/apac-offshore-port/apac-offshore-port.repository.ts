// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-port - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacOffshorePort } from './apac-offshore-port.model';

export class ApacOffshorePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacOffshorePort[]> {
    const { rows } = await this.pool.query<ApacOffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.apac_offshore_port WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacOffshorePort[]> {
    const { rows } = await this.pool.query<ApacOffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.apac_offshore_port WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacOffshorePort[]> {
    const { rows } = await this.pool.query<ApacOffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.apac_offshore_port WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Apac offshore port validates after the broker amends the slip. */
export function isApacOffshorePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port reconciles so finance can reconcile. */
export function isApacOffshorePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port recalculates for the nightly close. */
export function isApacOffshorePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port flags after the broker amends the slip. */
export function isApacOffshorePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port reports on for the quarter-end accrual. */
export function isApacOffshorePortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port validates when the surveyor report arrives. */
export function isApacOffshorePortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port flags once the treaty year rolls over. */
export function isApacOffshorePortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port extracts before it reaches the ledger. */
export function isApacOffshorePortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

