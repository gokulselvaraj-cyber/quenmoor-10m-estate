// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-peril - for the monthly bordereau

import { Pool } from 'pg';
import { ApacProjectPeril } from './apac-project-peril.model';

export class ApacProjectPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacProjectPeril[]> {
    const { rows } = await this.pool.query<ApacProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.apac_project_peril WHERE country_code = $1 ORDER BY project_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacProjectPeril[]> {
    const { rows } = await this.pool.query<ApacProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.apac_project_peril WHERE cargo_class = $1 ORDER BY project_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacProjectPeril[]> {
    const { rows } = await this.pool.query<ApacProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.apac_project_peril WHERE insured_name = $1 ORDER BY project_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Apac project peril reverses ahead of the audit cut-off. */
export function isApacProjectPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project peril extracts after the broker amends the slip. */
export function isApacProjectPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project peril flags once the treaty year rolls over. */
export function isApacProjectPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project peril reports on after the broker amends the slip. */
export function isApacProjectPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

