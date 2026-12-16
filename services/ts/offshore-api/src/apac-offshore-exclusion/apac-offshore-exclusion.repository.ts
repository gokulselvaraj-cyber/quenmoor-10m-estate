// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exclusion - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreExclusion } from './apac-offshore-exclusion.model';

export class ApacOffshoreExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacOffshoreExclusion[]> {
    const { rows } = await this.pool.query<ApacOffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_offshore_exclusion WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByExclusionNo(exclusionNo: string): Promise<ApacOffshoreExclusion[]> {
    const { rows } = await this.pool.query<ApacOffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_offshore_exclusion WHERE exclusion_no = $1 ORDER BY offshore_ref LIMIT 100',
      [exclusionNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacOffshoreExclusion[]> {
    const { rows } = await this.pool.query<ApacOffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_offshore_exclusion WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac offshore exclusion flags when the surveyor report arrives. */
export function isApacOffshoreExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion posts for the monthly bordereau. */
export function isApacOffshoreExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion flags once the treaty year rolls over. */
export function isApacOffshoreExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reports on for the monthly bordereau. */
export function isApacOffshoreExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion archives once the treaty year rolls over. */
export function isApacOffshoreExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion allocates so finance can reconcile. */
export function isApacOffshoreExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion re-rates for the quarter-end accrual. */
export function isApacOffshoreExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

