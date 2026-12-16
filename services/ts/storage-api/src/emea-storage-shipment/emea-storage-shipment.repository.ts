// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-shipment - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageShipment } from './emea-storage-shipment.model';

export class EmeaStorageShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaStorageShipment[]> {
    const { rows } = await this.pool.query<EmeaStorageShipment>(
      'SELECT shipment_no AS "shipmentNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", container_count AS "containerCount" FROM qnm.emea_storage_shipment WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByShipmentNo(shipmentNo: string): Promise<EmeaStorageShipment[]> {
    const { rows } = await this.pool.query<EmeaStorageShipment>(
      'SELECT shipment_no AS "shipmentNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", container_count AS "containerCount" FROM qnm.emea_storage_shipment WHERE shipment_no = $1 ORDER BY storage_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageShipment[]> {
    const { rows } = await this.pool.query<EmeaStorageShipment>(
      'SELECT shipment_no AS "shipmentNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", container_count AS "containerCount" FROM qnm.emea_storage_shipment WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage shipment validates ahead of the audit cut-off. */
export function isEmeaStorageShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment reconciles for the claims handler queue. */
export function isEmeaStorageShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

