// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-carrier - for the claims handler queue

import { Pool } from 'pg';
import { ProjectCarrier } from './project-carrier.model';

export class ProjectCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ProjectCarrier[]> {
    const { rows } = await this.pool.query<ProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.project_carrier WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ProjectCarrier[]> {
    const { rows } = await this.pool.query<ProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.project_carrier WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<ProjectCarrier[]> {
    const { rows } = await this.pool.query<ProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.project_carrier WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Project carrier archives before it reaches the ledger. */
export function isProjectCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier reverses once the treaty year rolls over. */
export function isProjectCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier allocates when the surveyor report arrives. */
export function isProjectCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier validates for the nightly close. */
export function isProjectCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier archives for the quarter-end accrual. */
export function isProjectCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier reconciles so finance can reconcile. */
export function isProjectCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project carrier archives for the claims handler queue. */
export function isProjectCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier enriches for the nightly close. */
export function isProjectCarrierWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier posts after the broker amends the slip. */
export function isProjectCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier validates when the vessel changes flag. */
export function isProjectCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

