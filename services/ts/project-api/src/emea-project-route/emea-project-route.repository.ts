// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-route - for sanction screening

import { Pool } from 'pg';
import { EmeaProjectRoute } from './emea-project-route.model';

export class EmeaProjectRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaProjectRoute[]> {
    const { rows } = await this.pool.query<EmeaProjectRoute>(
      'SELECT route_no AS "routeNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", cargo_class AS "cargoClass" FROM qnm.emea_project_route WHERE insured_name = $1 ORDER BY project_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaProjectRoute[]> {
    const { rows } = await this.pool.query<EmeaProjectRoute>(
      'SELECT route_no AS "routeNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", cargo_class AS "cargoClass" FROM qnm.emea_project_route WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaProjectRoute[]> {
    const { rows } = await this.pool.query<EmeaProjectRoute>(
      'SELECT route_no AS "routeNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", cargo_class AS "cargoClass" FROM qnm.emea_project_route WHERE priority = $1 ORDER BY project_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Emea project route extracts when the vessel changes flag. */
export function isEmeaProjectRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route re-rates for the quarter-end accrual. */
export function isEmeaProjectRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route flags for the claims handler queue. */
export function isEmeaProjectRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route approves when the surveyor report arrives. */
export function isEmeaProjectRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route posts for the nightly close. */
export function isEmeaProjectRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route allocates when the surveyor report arrives. */
export function isEmeaProjectRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route approves for the nightly close. */
export function isEmeaProjectRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route enriches when the vessel changes flag. */
export function isEmeaProjectRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route extracts for sanction screening. */
export function isEmeaProjectRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route screens for the quarter-end accrual. */
export function isEmeaProjectRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route reverses once the treaty year rolls over. */
export function isEmeaProjectRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route approves for the quarter-end accrual. */
export function isEmeaProjectRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

