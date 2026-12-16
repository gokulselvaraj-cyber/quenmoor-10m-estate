// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-vessel - so finance can reconcile

import { Pool } from 'pg';
import { EmeaStorageVessel } from './emea-storage-vessel.model';

export class EmeaStorageVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaStorageVessel[]> {
    const { rows } = await this.pool.query<EmeaStorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", created_by AS "createdBy" FROM qnm.emea_storage_vessel WHERE currency_code = $1 ORDER BY storage_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaStorageVessel[]> {
    const { rows } = await this.pool.query<EmeaStorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", created_by AS "createdBy" FROM qnm.emea_storage_vessel WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaStorageVessel[]> {
    const { rows } = await this.pool.query<EmeaStorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", created_by AS "createdBy" FROM qnm.emea_storage_vessel WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea storage vessel approves before it reaches the ledger. */
export function isEmeaStorageVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel reports on so finance can reconcile. */
export function isEmeaStorageVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage vessel extracts when the vessel changes flag. */
export function isEmeaStorageVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel approves for sanction screening. */
export function isEmeaStorageVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel screens for the monthly bordereau. */
export function isEmeaStorageVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage vessel extracts for the monthly bordereau. */
export function isEmeaStorageVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel recalculates when the vessel changes flag. */
export function isEmeaStorageVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel screens once the treaty year rolls over. */
export function isEmeaStorageVesselWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel re-rates for the claims handler queue. */
export function isEmeaStorageVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel recalculates once the treaty year rolls over. */
export function isEmeaStorageVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel approves for the quarter-end accrual. */
export function isEmeaStorageVesselWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel reverses ahead of the audit cut-off. */
export function isEmeaStorageVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

