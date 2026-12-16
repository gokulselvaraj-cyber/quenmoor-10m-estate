// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-accumulation - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacProjectAccumulation } from './apac-project-accumulation.model';

export class ApacProjectAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectAccumulation[]> {
    const { rows } = await this.pool.query<ApacProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", reserve_amount AS "reserveAmount" FROM qnm.apac_project_accumulation WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ApacProjectAccumulation[]> {
    const { rows } = await this.pool.query<ApacProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", reserve_amount AS "reserveAmount" FROM qnm.apac_project_accumulation WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacProjectAccumulation[]> {
    const { rows } = await this.pool.query<ApacProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", reserve_amount AS "reserveAmount" FROM qnm.apac_project_accumulation WHERE insured_name = $1 ORDER BY project_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac project accumulation flags for the monthly bordereau. */
export function isApacProjectAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation re-rates when the surveyor report arrives. */
export function isApacProjectAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation allocates when the surveyor report arrives. */
export function isApacProjectAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation approves for the nightly close. */
export function isApacProjectAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation loads ahead of the audit cut-off. */
export function isApacProjectAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation flags for the monthly bordereau. */
export function isApacProjectAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation screens for the nightly close. */
export function isApacProjectAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation screens ahead of the audit cut-off. */
export function isApacProjectAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reverses after the broker amends the slip. */
export function isApacProjectAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation loads for the claims handler queue. */
export function isApacProjectAccumulationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

