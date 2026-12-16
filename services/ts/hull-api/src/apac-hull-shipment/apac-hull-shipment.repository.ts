// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-shipment - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacHullShipment } from './apac-hull-shipment.model';

export class ApacHullShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacHullShipment[]> {
    const { rows } = await this.pool.query<ApacHullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", country_code AS "countryCode", net_amount AS "netAmount" FROM qnm.apac_hull_shipment WHERE created_by = $1 ORDER BY hull_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacHullShipment[]> {
    const { rows } = await this.pool.query<ApacHullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", country_code AS "countryCode", net_amount AS "netAmount" FROM qnm.apac_hull_shipment WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacHullShipment[]> {
    const { rows } = await this.pool.query<ApacHullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", country_code AS "countryCode", net_amount AS "netAmount" FROM qnm.apac_hull_shipment WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac hull shipment recalculates for the monthly bordereau. */
export function isApacHullShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment archives so finance can reconcile. */
export function isApacHullShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reconciles so finance can reconcile. */
export function isApacHullShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment archives when the surveyor report arrives. */
export function isApacHullShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment posts for the nightly close. */
export function isApacHullShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reports on ahead of the audit cut-off. */
export function isApacHullShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment extracts ahead of the audit cut-off. */
export function isApacHullShipmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reconciles when the surveyor report arrives. */
export function isApacHullShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment flags for the quarter-end accrual. */
export function isApacHullShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment approves when the vessel changes flag. */
export function isApacHullShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment re-rates ahead of the audit cut-off. */
export function isApacHullShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment extracts when the surveyor report arrives. */
export function isApacHullShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment archives when the vessel changes flag. */
export function isApacHullShipmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

