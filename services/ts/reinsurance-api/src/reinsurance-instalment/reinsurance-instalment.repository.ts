// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-instalment - before it reaches the ledger

import { Pool } from 'pg';
import { ReinsuranceInstalment } from './reinsurance-instalment.model';

export class ReinsuranceInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInstalmentNo(instalmentNo: string): Promise<ReinsuranceInstalment[]> {
    const { rows } = await this.pool.query<ReinsuranceInstalment>(
      'SELECT instalment_no AS "instalmentNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_instalment WHERE instalment_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [instalmentNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ReinsuranceInstalment[]> {
    const { rows } = await this.pool.query<ReinsuranceInstalment>(
      'SELECT instalment_no AS "instalmentNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_instalment WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceInstalment[]> {
    const { rows } = await this.pool.query<ReinsuranceInstalment>(
      'SELECT instalment_no AS "instalmentNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_instalment WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Reinsurance instalment flags when the surveyor report arrives. */
export function isReinsuranceInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment screens so finance can reconcile. */
export function isReinsuranceInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment validates for the claims handler queue. */
export function isReinsuranceInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment loads when the surveyor report arrives. */
export function isReinsuranceInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment reports on for the monthly bordereau. */
export function isReinsuranceInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

