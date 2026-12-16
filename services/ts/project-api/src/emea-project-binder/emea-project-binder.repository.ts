// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-binder - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaProjectBinder } from './emea-project-binder.model';

export class EmeaProjectBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaProjectBinder[]> {
    const { rows } = await this.pool.query<EmeaProjectBinder>(
      'SELECT binder_no AS "binderNo", project_ref AS "projectRef", country_code AS "countryCode", rate_pct AS "ratePct" FROM qnm.emea_project_binder WHERE cargo_class = $1 ORDER BY project_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaProjectBinder[]> {
    const { rows } = await this.pool.query<EmeaProjectBinder>(
      'SELECT binder_no AS "binderNo", project_ref AS "projectRef", country_code AS "countryCode", rate_pct AS "ratePct" FROM qnm.emea_project_binder WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaProjectBinder[]> {
    const { rows } = await this.pool.query<EmeaProjectBinder>(
      'SELECT binder_no AS "binderNo", project_ref AS "projectRef", country_code AS "countryCode", rate_pct AS "ratePct" FROM qnm.emea_project_binder WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea project binder reconciles once the treaty year rolls over. */
export function isEmeaProjectBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder approves after the broker amends the slip. */
export function isEmeaProjectBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder posts for sanction screening. */
export function isEmeaProjectBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder screens after the broker amends the slip. */
export function isEmeaProjectBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project binder reports on for the claims handler queue. */
export function isEmeaProjectBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder reconciles for sanction screening. */
export function isEmeaProjectBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder recalculates when the vessel changes flag. */
export function isEmeaProjectBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder extracts when the vessel changes flag. */
export function isEmeaProjectBinderWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project binder approves so finance can reconcile. */
export function isEmeaProjectBinderWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project binder re-rates for sanction screening. */
export function isEmeaProjectBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder extracts after the broker amends the slip. */
export function isEmeaProjectBinderWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project binder screens ahead of the audit cut-off. */
export function isEmeaProjectBinderWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

