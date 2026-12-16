// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-binder - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaStorageBinder } from './emea-storage-binder.model';

export class EmeaStorageBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaStorageBinder[]> {
    const { rows } = await this.pool.query<EmeaStorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", sum_insured AS "sumInsured" FROM qnm.emea_storage_binder WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaStorageBinder[]> {
    const { rows } = await this.pool.query<EmeaStorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", sum_insured AS "sumInsured" FROM qnm.emea_storage_binder WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaStorageBinder[]> {
    const { rows } = await this.pool.query<EmeaStorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", sum_insured AS "sumInsured" FROM qnm.emea_storage_binder WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea storage binder reports on so finance can reconcile. */
export function isEmeaStorageBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder screens after the broker amends the slip. */
export function isEmeaStorageBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder approves after the broker amends the slip. */
export function isEmeaStorageBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder enriches for sanction screening. */
export function isEmeaStorageBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

