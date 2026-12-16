// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-shipment - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaCargoShipment } from './emea-cargo-shipment.model';

export class EmeaCargoShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaCargoShipment[]> {
    const { rows } = await this.pool.query<EmeaCargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", quantity AS "quantity" FROM qnm.emea_cargo_shipment WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaCargoShipment[]> {
    const { rows } = await this.pool.query<EmeaCargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", quantity AS "quantity" FROM qnm.emea_cargo_shipment WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByShipmentNo(shipmentNo: string): Promise<EmeaCargoShipment[]> {
    const { rows } = await this.pool.query<EmeaCargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", quantity AS "quantity" FROM qnm.emea_cargo_shipment WHERE shipment_no = $1 ORDER BY cargo_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

}

/** Emea cargo shipment enriches once the treaty year rolls over. */
export function isEmeaCargoShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment validates for the claims handler queue. */
export function isEmeaCargoShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment approves for the claims handler queue. */
export function isEmeaCargoShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

