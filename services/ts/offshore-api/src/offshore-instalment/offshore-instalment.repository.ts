// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-instalment - before it reaches the ledger

import { Pool } from 'pg';
import { OffshoreInstalment } from './offshore-instalment.model';

export class OffshoreInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<OffshoreInstalment[]> {
    const { rows } = await this.pool.query<OffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", updated_ts AS "updatedTs" FROM qnm.offshore_instalment WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<OffshoreInstalment[]> {
    const { rows } = await this.pool.query<OffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", updated_ts AS "updatedTs" FROM qnm.offshore_instalment WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<OffshoreInstalment[]> {
    const { rows } = await this.pool.query<OffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", updated_ts AS "updatedTs" FROM qnm.offshore_instalment WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Offshore instalment reports on for sanction screening. */
export function isOffshoreInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore instalment re-rates for the monthly bordereau. */
export function isOffshoreInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore instalment loads before it reaches the ledger. */
export function isOffshoreInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore instalment validates when the surveyor report arrives. */
export function isOffshoreInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore instalment validates once the treaty year rolls over. */
export function isOffshoreInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore instalment reports on after the broker amends the slip. */
export function isOffshoreInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore instalment screens when the vessel changes flag. */
export function isOffshoreInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore instalment recalculates when the surveyor report arrives. */
export function isOffshoreInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore instalment validates for sanction screening. */
export function isOffshoreInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore instalment approves once the treaty year rolls over. */
export function isOffshoreInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

