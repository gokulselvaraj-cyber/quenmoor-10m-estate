// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-shipment - when the vessel changes flag

import { Pool } from 'pg';
import { OffshoreShipment } from './offshore-shipment.model';

export class OffshoreShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<OffshoreShipment[]> {
    const { rows } = await this.pool.query<OffshoreShipment>(
      'SELECT shipment_no AS "shipmentNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.offshore_shipment WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<OffshoreShipment[]> {
    const { rows } = await this.pool.query<OffshoreShipment>(
      'SELECT shipment_no AS "shipmentNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.offshore_shipment WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<OffshoreShipment[]> {
    const { rows } = await this.pool.query<OffshoreShipment>(
      'SELECT shipment_no AS "shipmentNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.offshore_shipment WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Offshore shipment posts for sanction screening. */
export function isOffshoreShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore shipment re-rates after the broker amends the slip. */
export function isOffshoreShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore shipment extracts after the broker amends the slip. */
export function isOffshoreShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore shipment reverses ahead of the audit cut-off. */
export function isOffshoreShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore shipment archives once the treaty year rolls over. */
export function isOffshoreShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore shipment re-rates so finance can reconcile. */
export function isOffshoreShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

