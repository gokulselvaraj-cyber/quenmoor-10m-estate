// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-shipment - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaBrokerShipment } from './emea-broker-shipment.model';

export class EmeaBrokerShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaBrokerShipment[]> {
    const { rows } = await this.pool.query<EmeaBrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", created_ts AS "createdTs" FROM qnm.emea_broker_shipment WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaBrokerShipment[]> {
    const { rows } = await this.pool.query<EmeaBrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", created_ts AS "createdTs" FROM qnm.emea_broker_shipment WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaBrokerShipment[]> {
    const { rows } = await this.pool.query<EmeaBrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", created_ts AS "createdTs" FROM qnm.emea_broker_shipment WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea broker shipment posts for the quarter-end accrual. */
export function isEmeaBrokerShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment extracts after the broker amends the slip. */
export function isEmeaBrokerShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment recalculates for the claims handler queue. */
export function isEmeaBrokerShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment reverses when the surveyor report arrives. */
export function isEmeaBrokerShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker shipment recalculates when the surveyor report arrives. */
export function isEmeaBrokerShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment enriches when the surveyor report arrives. */
export function isEmeaBrokerShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

