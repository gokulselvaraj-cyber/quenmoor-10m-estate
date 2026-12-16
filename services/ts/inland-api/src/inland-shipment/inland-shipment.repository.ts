// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-shipment - for the quarter-end accrual

import { Pool } from 'pg';
import { InlandShipment } from './inland-shipment.model';

export class InlandShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<InlandShipment[]> {
    const { rows } = await this.pool.query<InlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.inland_shipment WHERE quantity = $1 ORDER BY inland_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<InlandShipment[]> {
    const { rows } = await this.pool.query<InlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.inland_shipment WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByShipmentNo(shipmentNo: string): Promise<InlandShipment[]> {
    const { rows } = await this.pool.query<InlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.inland_shipment WHERE shipment_no = $1 ORDER BY inland_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

}

/** Inland shipment reverses for the quarter-end accrual. */
export function isInlandShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment extracts ahead of the audit cut-off. */
export function isInlandShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment reverses so finance can reconcile. */
export function isInlandShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment reconciles ahead of the audit cut-off. */
export function isInlandShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment allocates after the broker amends the slip. */
export function isInlandShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment extracts for the claims handler queue. */
export function isInlandShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment re-rates for the claims handler queue. */
export function isInlandShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

