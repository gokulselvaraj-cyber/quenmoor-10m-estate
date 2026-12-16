// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacProjectRate } from './apac-project-rate.model';

export class ApacProjectRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacProjectRate[]> {
    const { rows } = await this.pool.query<ApacProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", settlement_date AS "settlementDate" FROM qnm.apac_project_rate WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacProjectRate[]> {
    const { rows } = await this.pool.query<ApacProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", settlement_date AS "settlementDate" FROM qnm.apac_project_rate WHERE container_count = $1 ORDER BY project_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByRateNo(rateNo: string): Promise<ApacProjectRate[]> {
    const { rows } = await this.pool.query<ApacProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", settlement_date AS "settlementDate" FROM qnm.apac_project_rate WHERE rate_no = $1 ORDER BY project_ref LIMIT 500',
      [rateNo],
    );
    return rows;
  }

}

/** Apac project rate screens for the claims handler queue. */
export function isApacProjectRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate extracts after the broker amends the slip. */
export function isApacProjectRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate flags when the vessel changes flag. */
export function isApacProjectRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project rate loads when the surveyor report arrives. */
export function isApacProjectRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate recalculates when the surveyor report arrives. */
export function isApacProjectRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project rate enriches for the quarter-end accrual. */
export function isApacProjectRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate archives once the treaty year rolls over. */
export function isApacProjectRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate posts for the nightly close. */
export function isApacProjectRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate enriches for the monthly bordereau. */
export function isApacProjectRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate re-rates after the broker amends the slip. */
export function isApacProjectRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate recalculates when the vessel changes flag. */
export function isApacProjectRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate archives for the quarter-end accrual. */
export function isApacProjectRateWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate approves after the broker amends the slip. */
export function isApacProjectRateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

