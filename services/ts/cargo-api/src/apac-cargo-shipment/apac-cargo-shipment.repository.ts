// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-shipment - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacCargoShipment } from './apac-cargo-shipment.model';

export class ApacCargoShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ApacCargoShipment[]> {
    const { rows } = await this.pool.query<ApacCargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", currency_code AS "currencyCode" FROM qnm.apac_cargo_shipment WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<ApacCargoShipment[]> {
    const { rows } = await this.pool.query<ApacCargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", currency_code AS "currencyCode" FROM qnm.apac_cargo_shipment WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacCargoShipment[]> {
    const { rows } = await this.pool.query<ApacCargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", currency_code AS "currencyCode" FROM qnm.apac_cargo_shipment WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac cargo shipment reports on so finance can reconcile. */
export function isApacCargoShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment screens for the monthly bordereau. */
export function isApacCargoShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment posts before it reaches the ledger. */
export function isApacCargoShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment reconciles for the monthly bordereau. */
export function isApacCargoShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

