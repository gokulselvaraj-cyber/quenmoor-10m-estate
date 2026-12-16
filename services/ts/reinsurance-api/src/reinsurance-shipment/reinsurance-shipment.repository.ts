// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-shipment - after the broker amends the slip

import { Pool } from 'pg';
import { ReinsuranceShipment } from './reinsurance-shipment.model';

export class ReinsuranceShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ReinsuranceShipment[]> {
    const { rows } = await this.pool.query<ReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.reinsurance_shipment WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceShipment[]> {
    const { rows } = await this.pool.query<ReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.reinsurance_shipment WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<ReinsuranceShipment[]> {
    const { rows } = await this.pool.query<ReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.reinsurance_shipment WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Reinsurance shipment screens when the vessel changes flag. */
export function isReinsuranceShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment enriches before it reaches the ledger. */
export function isReinsuranceShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment validates when the surveyor report arrives. */
export function isReinsuranceShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment re-rates once the treaty year rolls over. */
export function isReinsuranceShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment loads when the surveyor report arrives. */
export function isReinsuranceShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment loads so finance can reconcile. */
export function isReinsuranceShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment reverses for the claims handler queue. */
export function isReinsuranceShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment extracts so finance can reconcile. */
export function isReinsuranceShipmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment allocates once the treaty year rolls over. */
export function isReinsuranceShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment extracts for the claims handler queue. */
export function isReinsuranceShipmentWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment allocates when the vessel changes flag. */
export function isReinsuranceShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment archives when the surveyor report arrives. */
export function isReinsuranceShipmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment archives so finance can reconcile. */
export function isReinsuranceShipmentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

