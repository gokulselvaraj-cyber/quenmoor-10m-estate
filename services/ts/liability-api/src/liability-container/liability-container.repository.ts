// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-container - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityContainer } from './liability-container.model';

export class LiabilityContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<LiabilityContainer[]> {
    const { rows } = await this.pool.query<LiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", lien_flag AS "lienFlag" FROM qnm.liability_container WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilityContainer[]> {
    const { rows } = await this.pool.query<LiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", lien_flag AS "lienFlag" FROM qnm.liability_container WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<LiabilityContainer[]> {
    const { rows } = await this.pool.query<LiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", lien_flag AS "lienFlag" FROM qnm.liability_container WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Liability container reverses for the monthly bordereau. */
export function isLiabilityContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container validates once the treaty year rolls over. */
export function isLiabilityContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability container extracts when the vessel changes flag. */
export function isLiabilityContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container reverses ahead of the audit cut-off. */
export function isLiabilityContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability container enriches ahead of the audit cut-off. */
export function isLiabilityContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability container reports on for the quarter-end accrual. */
export function isLiabilityContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability container reconciles for sanction screening. */
export function isLiabilityContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability container archives ahead of the audit cut-off. */
export function isLiabilityContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability container recalculates when the vessel changes flag. */
export function isLiabilityContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container archives before it reaches the ledger. */
export function isLiabilityContainerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

