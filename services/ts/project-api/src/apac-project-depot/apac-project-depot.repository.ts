// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-depot - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacProjectDepot } from './apac-project-depot.model';

export class ApacProjectDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacProjectDepot[]> {
    const { rows } = await this.pool.query<ApacProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.apac_project_depot WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<ApacProjectDepot[]> {
    const { rows } = await this.pool.query<ApacProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.apac_project_depot WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacProjectDepot[]> {
    const { rows } = await this.pool.query<ApacProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.apac_project_depot WHERE currency_code = $1 ORDER BY project_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac project depot validates for the monthly bordereau. */
export function isApacProjectDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project depot reverses so finance can reconcile. */
export function isApacProjectDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project depot reconciles for the monthly bordereau. */
export function isApacProjectDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot archives for sanction screening. */
export function isApacProjectDepotWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot loads for the nightly close. */
export function isApacProjectDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot validates for the claims handler queue. */
export function isApacProjectDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot allocates so finance can reconcile. */
export function isApacProjectDepotWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot reconciles for sanction screening. */
export function isApacProjectDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project depot flags for the quarter-end accrual. */
export function isApacProjectDepotWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

