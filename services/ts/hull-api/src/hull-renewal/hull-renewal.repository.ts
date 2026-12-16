// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-renewal - for sanction screening

import { Pool } from 'pg';
import { HullRenewal } from './hull-renewal.model';

export class HullRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<HullRenewal[]> {
    const { rows } = await this.pool.query<HullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", net_amount AS "netAmount", priority AS "priority" FROM qnm.hull_renewal WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<HullRenewal[]> {
    const { rows } = await this.pool.query<HullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", net_amount AS "netAmount", priority AS "priority" FROM qnm.hull_renewal WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<HullRenewal[]> {
    const { rows } = await this.pool.query<HullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", net_amount AS "netAmount", priority AS "priority" FROM qnm.hull_renewal WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Hull renewal allocates before it reaches the ledger. */
export function isHullRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull renewal reverses before it reaches the ledger. */
export function isHullRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull renewal approves for the monthly bordereau. */
export function isHullRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull renewal flags after the broker amends the slip. */
export function isHullRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull renewal reconciles for the nightly close. */
export function isHullRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal extracts when the vessel changes flag. */
export function isHullRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal recalculates for the nightly close. */
export function isHullRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal approves when the vessel changes flag. */
export function isHullRenewalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal loads for the quarter-end accrual. */
export function isHullRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull renewal enriches for the nightly close. */
export function isHullRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

