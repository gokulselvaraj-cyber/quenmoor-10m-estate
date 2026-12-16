// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-bordereau - for sanction screening

import { Pool } from 'pg';
import { OffshoreBordereau } from './offshore-bordereau.model';

export class OffshoreBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<OffshoreBordereau[]> {
    const { rows } = await this.pool.query<OffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", gross_amount AS "grossAmount" FROM qnm.offshore_bordereau WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<OffshoreBordereau[]> {
    const { rows } = await this.pool.query<OffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", gross_amount AS "grossAmount" FROM qnm.offshore_bordereau WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<OffshoreBordereau[]> {
    const { rows } = await this.pool.query<OffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", gross_amount AS "grossAmount" FROM qnm.offshore_bordereau WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Offshore bordereau archives so finance can reconcile. */
export function isOffshoreBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore bordereau reverses for the monthly bordereau. */
export function isOffshoreBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore bordereau reports on after the broker amends the slip. */
export function isOffshoreBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore bordereau loads for the claims handler queue. */
export function isOffshoreBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

