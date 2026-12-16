// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-peril - so finance can reconcile

import { Pool } from 'pg';
import { ApacMarinePeril } from './apac-marine-peril.model';

export class ApacMarinePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilNo(perilNo: string): Promise<ApacMarinePeril[]> {
    const { rows } = await this.pool.query<ApacMarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.apac_marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 500',
      [perilNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarinePeril[]> {
    const { rows } = await this.pool.query<ApacMarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.apac_marine_peril WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByPerilNo2(perilNo: string): Promise<ApacMarinePeril[]> {
    const { rows } = await this.pool.query<ApacMarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.apac_marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 500',
      [perilNo],
    );
    return rows;
  }

}

/** Apac marine peril validates for the nightly close. */
export function isApacMarinePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril approves for sanction screening. */
export function isApacMarinePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril reports on for the claims handler queue. */
export function isApacMarinePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril approves once the treaty year rolls over. */
export function isApacMarinePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril reconciles for the quarter-end accrual. */
export function isApacMarinePerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril flags before it reaches the ledger. */
export function isApacMarinePerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril archives for the nightly close. */
export function isApacMarinePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril recalculates for the monthly bordereau. */
export function isApacMarinePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril posts so finance can reconcile. */
export function isApacMarinePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril screens when the surveyor report arrives. */
export function isApacMarinePerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril screens for the monthly bordereau. */
export function isApacMarinePerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

