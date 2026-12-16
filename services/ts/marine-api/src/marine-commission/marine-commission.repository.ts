// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-commission - when the surveyor report arrives

import { Pool } from 'pg';
import { MarineCommission } from './marine-commission.model';

export class MarineCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<MarineCommission[]> {
    const { rows } = await this.pool.query<MarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.marine_commission WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<MarineCommission[]> {
    const { rows } = await this.pool.query<MarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.marine_commission WHERE net_amount = $1 ORDER BY marine_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<MarineCommission[]> {
    const { rows } = await this.pool.query<MarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.marine_commission WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Marine commission posts for sanction screening. */
export function isMarineCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission reconciles once the treaty year rolls over. */
export function isMarineCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine commission extracts so finance can reconcile. */
export function isMarineCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission posts when the surveyor report arrives. */
export function isMarineCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission reverses for the monthly bordereau. */
export function isMarineCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission approves for the monthly bordereau. */
export function isMarineCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission validates for the nightly close. */
export function isMarineCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission archives for the monthly bordereau. */
export function isMarineCommissionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine commission reconciles for the monthly bordereau. */
export function isMarineCommissionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission allocates for the monthly bordereau. */
export function isMarineCommissionWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission enriches for the quarter-end accrual. */
export function isMarineCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission validates for the quarter-end accrual. */
export function isMarineCommissionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission screens after the broker amends the slip. */
export function isMarineCommissionWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

