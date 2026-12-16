// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-bordereau - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaMarineBordereau } from './emea-marine-bordereau.model';

export class EmeaMarineBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaMarineBordereau[]> {
    const { rows } = await this.pool.query<EmeaMarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", rate_pct AS "ratePct", peril_code AS "perilCode" FROM qnm.emea_marine_bordereau WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<EmeaMarineBordereau[]> {
    const { rows } = await this.pool.query<EmeaMarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", rate_pct AS "ratePct", peril_code AS "perilCode" FROM qnm.emea_marine_bordereau WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarineBordereau[]> {
    const { rows } = await this.pool.query<EmeaMarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", rate_pct AS "ratePct", peril_code AS "perilCode" FROM qnm.emea_marine_bordereau WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea marine bordereau reverses after the broker amends the slip. */
export function isEmeaMarineBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reports on after the broker amends the slip. */
export function isEmeaMarineBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau re-rates when the surveyor report arrives. */
export function isEmeaMarineBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau allocates for sanction screening. */
export function isEmeaMarineBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reports on for the monthly bordereau. */
export function isEmeaMarineBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau allocates when the surveyor report arrives. */
export function isEmeaMarineBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

