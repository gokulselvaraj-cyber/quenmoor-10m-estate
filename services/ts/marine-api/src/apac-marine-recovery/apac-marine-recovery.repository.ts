// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-recovery - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacMarineRecovery } from './apac-marine-recovery.model';

export class ApacMarineRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacMarineRecovery[]> {
    const { rows } = await this.pool.query<ApacMarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", remarks AS "remarks" FROM qnm.apac_marine_recovery WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacMarineRecovery[]> {
    const { rows } = await this.pool.query<ApacMarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", remarks AS "remarks" FROM qnm.apac_marine_recovery WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByRecoveryNo(recoveryNo: string): Promise<ApacMarineRecovery[]> {
    const { rows } = await this.pool.query<ApacMarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", remarks AS "remarks" FROM qnm.apac_marine_recovery WHERE recovery_no = $1 ORDER BY marine_ref LIMIT 500',
      [recoveryNo],
    );
    return rows;
  }

}

/** Apac marine recovery reconciles for the nightly close. */
export function isApacMarineRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine recovery validates when the vessel changes flag. */
export function isApacMarineRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery allocates ahead of the audit cut-off. */
export function isApacMarineRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery enriches for the nightly close. */
export function isApacMarineRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine recovery recalculates when the vessel changes flag. */
export function isApacMarineRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery extracts for sanction screening. */
export function isApacMarineRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine recovery loads so finance can reconcile. */
export function isApacMarineRecoveryWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

