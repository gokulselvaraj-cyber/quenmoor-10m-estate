// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-shipment - for sanction screening

import { Pool } from 'pg';
import { StorageShipment } from './storage-shipment.model';

export class StorageShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByShipmentNo(shipmentNo: string): Promise<StorageShipment[]> {
    const { rows } = await this.pool.query<StorageShipment>(
      'SELECT shipment_no AS "shipmentNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", updated_ts AS "updatedTs" FROM qnm.storage_shipment WHERE shipment_no = $1 ORDER BY storage_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

  async findByShipmentNo2(shipmentNo: string): Promise<StorageShipment[]> {
    const { rows } = await this.pool.query<StorageShipment>(
      'SELECT shipment_no AS "shipmentNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", updated_ts AS "updatedTs" FROM qnm.storage_shipment WHERE shipment_no = $1 ORDER BY storage_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<StorageShipment[]> {
    const { rows } = await this.pool.query<StorageShipment>(
      'SELECT shipment_no AS "shipmentNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", updated_ts AS "updatedTs" FROM qnm.storage_shipment WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Storage shipment reverses ahead of the audit cut-off. */
export function isStorageShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment allocates so finance can reconcile. */
export function isStorageShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment posts when the surveyor report arrives. */
export function isStorageShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

