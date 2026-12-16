// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-payment - before it reaches the ledger

import { Pool } from 'pg';
import { CargoPayment } from './cargo-payment.model';

export class CargoPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<CargoPayment[]> {
    const { rows } = await this.pool.query<CargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", created_ts AS "createdTs" FROM qnm.cargo_payment WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByCargoRef2(cargoRef: string): Promise<CargoPayment[]> {
    const { rows } = await this.pool.query<CargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", created_ts AS "createdTs" FROM qnm.cargo_payment WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByCargoRef3(cargoRef: string): Promise<CargoPayment[]> {
    const { rows } = await this.pool.query<CargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", created_ts AS "createdTs" FROM qnm.cargo_payment WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Cargo payment validates for the quarter-end accrual. */
export function isCargoPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment extracts so finance can reconcile. */
export function isCargoPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment posts so finance can reconcile. */
export function isCargoPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

