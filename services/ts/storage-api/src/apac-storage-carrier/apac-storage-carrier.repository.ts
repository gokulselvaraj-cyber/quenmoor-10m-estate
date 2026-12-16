// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-carrier - when the vessel changes flag

import { Pool } from 'pg';
import { ApacStorageCarrier } from './apac-storage-carrier.model';

export class ApacStorageCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacStorageCarrier[]> {
    const { rows } = await this.pool.query<ApacStorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", remarks AS "remarks" FROM qnm.apac_storage_carrier WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCarrierNo(carrierNo: string): Promise<ApacStorageCarrier[]> {
    const { rows } = await this.pool.query<ApacStorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", remarks AS "remarks" FROM qnm.apac_storage_carrier WHERE carrier_no = $1 ORDER BY storage_ref LIMIT 500',
      [carrierNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacStorageCarrier[]> {
    const { rows } = await this.pool.query<ApacStorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", remarks AS "remarks" FROM qnm.apac_storage_carrier WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac storage carrier allocates for sanction screening. */
export function isApacStorageCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier screens when the surveyor report arrives. */
export function isApacStorageCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier flags for the claims handler queue. */
export function isApacStorageCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

