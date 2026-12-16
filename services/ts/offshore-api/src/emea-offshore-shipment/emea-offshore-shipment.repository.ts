// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-shipment - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaOffshoreShipment } from './emea-offshore-shipment.model';

export class EmeaOffshoreShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaOffshoreShipment[]> {
    const { rows } = await this.pool.query<EmeaOffshoreShipment>(
      'SELECT shipment_no AS "shipmentNo", offshore_ref AS "offshoreRef", currency_code AS "currencyCode", status_code AS "statusCode" FROM qnm.emea_offshore_shipment WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaOffshoreShipment[]> {
    const { rows } = await this.pool.query<EmeaOffshoreShipment>(
      'SELECT shipment_no AS "shipmentNo", offshore_ref AS "offshoreRef", currency_code AS "currencyCode", status_code AS "statusCode" FROM qnm.emea_offshore_shipment WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<EmeaOffshoreShipment[]> {
    const { rows } = await this.pool.query<EmeaOffshoreShipment>(
      'SELECT shipment_no AS "shipmentNo", offshore_ref AS "offshoreRef", currency_code AS "currencyCode", status_code AS "statusCode" FROM qnm.emea_offshore_shipment WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea offshore shipment extracts so finance can reconcile. */
export function isEmeaOffshoreShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment validates for the quarter-end accrual. */
export function isEmeaOffshoreShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment screens for the nightly close. */
export function isEmeaOffshoreShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment approves before it reaches the ledger. */
export function isEmeaOffshoreShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment loads when the surveyor report arrives. */
export function isEmeaOffshoreShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment posts for the nightly close. */
export function isEmeaOffshoreShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment allocates for the quarter-end accrual. */
export function isEmeaOffshoreShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment loads for the quarter-end accrual. */
export function isEmeaOffshoreShipmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment reports on for the nightly close. */
export function isEmeaOffshoreShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment validates so finance can reconcile. */
export function isEmeaOffshoreShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment reports on for the claims handler queue. */
export function isEmeaOffshoreShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment screens for the monthly bordereau. */
export function isEmeaOffshoreShipmentWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment approves for the claims handler queue. */
export function isEmeaOffshoreShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

