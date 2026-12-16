// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-vessel - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectVessel } from './emea-project-vessel.model';

export class EmeaProjectVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectVessel[]> {
    const { rows } = await this.pool.query<EmeaProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.emea_project_vessel WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaProjectVessel[]> {
    const { rows } = await this.pool.query<EmeaProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.emea_project_vessel WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaProjectVessel[]> {
    const { rows } = await this.pool.query<EmeaProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.emea_project_vessel WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea project vessel posts for the claims handler queue. */
export function isEmeaProjectVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel recalculates for the nightly close. */
export function isEmeaProjectVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel allocates for the claims handler queue. */
export function isEmeaProjectVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel reconciles for sanction screening. */
export function isEmeaProjectVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel archives ahead of the audit cut-off. */
export function isEmeaProjectVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel flags for the quarter-end accrual. */
export function isEmeaProjectVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel allocates when the vessel changes flag. */
export function isEmeaProjectVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project vessel reconciles for the quarter-end accrual. */
export function isEmeaProjectVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel approves ahead of the audit cut-off. */
export function isEmeaProjectVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project vessel allocates after the broker amends the slip. */
export function isEmeaProjectVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

