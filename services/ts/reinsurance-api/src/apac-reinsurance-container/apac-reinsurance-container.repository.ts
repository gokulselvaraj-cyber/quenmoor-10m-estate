// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-container - after the broker amends the slip

import { Pool } from 'pg';
import { ApacReinsuranceContainer } from './apac-reinsurance-container.model';

export class ApacReinsuranceContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerNo(containerNo: string): Promise<ApacReinsuranceContainer[]> {
    const { rows } = await this.pool.query<ApacReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_reinsurance_container WHERE container_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [containerNo],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceContainer[]> {
    const { rows } = await this.pool.query<ApacReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_reinsurance_container WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByContainerNo2(containerNo: string): Promise<ApacReinsuranceContainer[]> {
    const { rows } = await this.pool.query<ApacReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_reinsurance_container WHERE container_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerNo],
    );
    return rows;
  }

}

/** Apac reinsurance container archives before it reaches the ledger. */
export function isApacReinsuranceContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container archives ahead of the audit cut-off. */
export function isApacReinsuranceContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container flags for sanction screening. */
export function isApacReinsuranceContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container posts for the quarter-end accrual. */
export function isApacReinsuranceContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container approves for the monthly bordereau. */
export function isApacReinsuranceContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reconciles so finance can reconcile. */
export function isApacReinsuranceContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reconciles once the treaty year rolls over. */
export function isApacReinsuranceContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container archives for sanction screening. */
export function isApacReinsuranceContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container archives for the nightly close. */
export function isApacReinsuranceContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container extracts when the vessel changes flag. */
export function isApacReinsuranceContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reconciles so finance can reconcile. */
export function isApacReinsuranceContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

