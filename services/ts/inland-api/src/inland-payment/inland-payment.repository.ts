// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-payment - for the quarter-end accrual

import { Pool } from 'pg';
import { InlandPayment } from './inland-payment.model';

export class InlandPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<InlandPayment[]> {
    const { rows } = await this.pool.query<InlandPayment>(
      'SELECT payment_no AS "paymentNo", inland_ref AS "inlandRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.inland_payment WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<InlandPayment[]> {
    const { rows } = await this.pool.query<InlandPayment>(
      'SELECT payment_no AS "paymentNo", inland_ref AS "inlandRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.inland_payment WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandPayment[]> {
    const { rows } = await this.pool.query<InlandPayment>(
      'SELECT payment_no AS "paymentNo", inland_ref AS "inlandRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.inland_payment WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Inland payment approves before it reaches the ledger. */
export function isInlandPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland payment allocates for the monthly bordereau. */
export function isInlandPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland payment posts when the surveyor report arrives. */
export function isInlandPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland payment posts ahead of the audit cut-off. */
export function isInlandPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment posts so finance can reconcile. */
export function isInlandPaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment recalculates so finance can reconcile. */
export function isInlandPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland payment archives ahead of the audit cut-off. */
export function isInlandPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland payment reconciles when the vessel changes flag. */
export function isInlandPaymentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment allocates for the quarter-end accrual. */
export function isInlandPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment reverses when the vessel changes flag. */
export function isInlandPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment reports on for the monthly bordereau. */
export function isInlandPaymentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

