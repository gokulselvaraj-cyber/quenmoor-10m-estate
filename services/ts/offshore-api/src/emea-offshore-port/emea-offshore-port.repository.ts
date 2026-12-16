// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-port - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaOffshorePort } from './emea-offshore-port.model';

export class EmeaOffshorePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaOffshorePort[]> {
    const { rows } = await this.pool.query<EmeaOffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", created_ts AS "createdTs" FROM qnm.emea_offshore_port WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaOffshorePort[]> {
    const { rows } = await this.pool.query<EmeaOffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", created_ts AS "createdTs" FROM qnm.emea_offshore_port WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshorePort[]> {
    const { rows } = await this.pool.query<EmeaOffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", created_ts AS "createdTs" FROM qnm.emea_offshore_port WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore port flags ahead of the audit cut-off. */
export function isEmeaOffshorePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port reconciles when the surveyor report arrives. */
export function isEmeaOffshorePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore port archives for the monthly bordereau. */
export function isEmeaOffshorePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port allocates once the treaty year rolls over. */
export function isEmeaOffshorePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port posts when the surveyor report arrives. */
export function isEmeaOffshorePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore port validates for the quarter-end accrual. */
export function isEmeaOffshorePortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port allocates for the claims handler queue. */
export function isEmeaOffshorePortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port allocates after the broker amends the slip. */
export function isEmeaOffshorePortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port reports on for the claims handler queue. */
export function isEmeaOffshorePortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

