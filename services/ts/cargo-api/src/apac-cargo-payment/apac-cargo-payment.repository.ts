// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-payment - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacCargoPayment } from './apac-cargo-payment.model';

export class ApacCargoPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacCargoPayment[]> {
    const { rows } = await this.pool.query<ApacCargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.apac_cargo_payment WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacCargoPayment[]> {
    const { rows } = await this.pool.query<ApacCargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.apac_cargo_payment WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacCargoPayment[]> {
    const { rows } = await this.pool.query<ApacCargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.apac_cargo_payment WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Apac cargo payment recalculates before it reaches the ledger. */
export function isApacCargoPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment allocates for the quarter-end accrual. */
export function isApacCargoPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment approves for the quarter-end accrual. */
export function isApacCargoPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment allocates when the surveyor report arrives. */
export function isApacCargoPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment recalculates for the monthly bordereau. */
export function isApacCargoPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment re-rates after the broker amends the slip. */
export function isApacCargoPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment reports on ahead of the audit cut-off. */
export function isApacCargoPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo payment flags before it reaches the ledger. */
export function isApacCargoPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment validates for the claims handler queue. */
export function isApacCargoPaymentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo payment screens when the surveyor report arrives. */
export function isApacCargoPaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo payment enriches before it reaches the ledger. */
export function isApacCargoPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

