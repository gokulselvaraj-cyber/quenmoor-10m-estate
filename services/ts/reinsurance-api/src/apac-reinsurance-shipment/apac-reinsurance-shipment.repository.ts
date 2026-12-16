// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-shipment - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacReinsuranceShipment } from './apac-reinsurance-shipment.model';

export class ApacReinsuranceShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByShipmentNo(shipmentNo: string): Promise<ApacReinsuranceShipment[]> {
    const { rows } = await this.pool.query<ApacReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.apac_reinsurance_shipment WHERE shipment_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [shipmentNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacReinsuranceShipment[]> {
    const { rows } = await this.pool.query<ApacReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.apac_reinsurance_shipment WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacReinsuranceShipment[]> {
    const { rows } = await this.pool.query<ApacReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.apac_reinsurance_shipment WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac reinsurance shipment screens ahead of the audit cut-off. */
export function isApacReinsuranceShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment screens for the quarter-end accrual. */
export function isApacReinsuranceShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment allocates for the quarter-end accrual. */
export function isApacReinsuranceShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment reports on for the nightly close. */
export function isApacReinsuranceShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

