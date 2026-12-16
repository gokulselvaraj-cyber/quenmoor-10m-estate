// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-port - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarinePort } from './emea-marine-port.model';

export class EmeaMarinePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaMarinePort[]> {
    const { rows } = await this.pool.query<EmeaMarinePort>(
      'SELECT port_no AS "portNo", marine_ref AS "marineRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.emea_marine_port WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<EmeaMarinePort[]> {
    const { rows } = await this.pool.query<EmeaMarinePort>(
      'SELECT port_no AS "portNo", marine_ref AS "marineRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.emea_marine_port WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaMarinePort[]> {
    const { rows } = await this.pool.query<EmeaMarinePort>(
      'SELECT port_no AS "portNo", marine_ref AS "marineRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.emea_marine_port WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea marine port posts so finance can reconcile. */
export function isEmeaMarinePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine port reconciles once the treaty year rolls over. */
export function isEmeaMarinePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port flags after the broker amends the slip. */
export function isEmeaMarinePortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine port posts for the monthly bordereau. */
export function isEmeaMarinePortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine port enriches after the broker amends the slip. */
export function isEmeaMarinePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine port loads for the nightly close. */
export function isEmeaMarinePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port re-rates for the monthly bordereau. */
export function isEmeaMarinePortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine port validates once the treaty year rolls over. */
export function isEmeaMarinePortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

