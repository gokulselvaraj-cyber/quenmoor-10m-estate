// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-port - when the vessel changes flag

import { Pool } from 'pg';
import { MarinePort } from './marine-port.model';

export class MarinePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<MarinePort[]> {
    const { rows } = await this.pool.query<MarinePort>(
      'SELECT port_no AS "portNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.marine_port WHERE insured_name = $1 ORDER BY marine_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<MarinePort[]> {
    const { rows } = await this.pool.query<MarinePort>(
      'SELECT port_no AS "portNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.marine_port WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<MarinePort[]> {
    const { rows } = await this.pool.query<MarinePort>(
      'SELECT port_no AS "portNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.marine_port WHERE port_no = $1 ORDER BY marine_ref LIMIT 100',
      [portNo],
    );
    return rows;
  }

}

/** Marine port re-rates after the broker amends the slip. */
export function isMarinePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port reports on after the broker amends the slip. */
export function isMarinePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port allocates for sanction screening. */
export function isMarinePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine port posts for the monthly bordereau. */
export function isMarinePortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port extracts for the quarter-end accrual. */
export function isMarinePortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port enriches for the quarter-end accrual. */
export function isMarinePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port reconciles ahead of the audit cut-off. */
export function isMarinePortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port screens for sanction screening. */
export function isMarinePortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port reports on when the vessel changes flag. */
export function isMarinePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

