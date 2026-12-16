// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-slip - for sanction screening

import { Pool } from 'pg';
import { ApacInlandSlip } from './apac-inland-slip.model';

export class ApacInlandSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacInlandSlip[]> {
    const { rows } = await this.pool.query<ApacInlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.apac_inland_slip WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findBySlipNo(slipNo: string): Promise<ApacInlandSlip[]> {
    const { rows } = await this.pool.query<ApacInlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.apac_inland_slip WHERE slip_no = $1 ORDER BY inland_ref LIMIT 500',
      [slipNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacInlandSlip[]> {
    const { rows } = await this.pool.query<ApacInlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.apac_inland_slip WHERE quantity = $1 ORDER BY inland_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Apac inland slip allocates ahead of the audit cut-off. */
export function isApacInlandSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip approves when the vessel changes flag. */
export function isApacInlandSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip screens for the quarter-end accrual. */
export function isApacInlandSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip allocates once the treaty year rolls over. */
export function isApacInlandSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip enriches for the claims handler queue. */
export function isApacInlandSlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip screens before it reaches the ledger. */
export function isApacInlandSlipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip recalculates once the treaty year rolls over. */
export function isApacInlandSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip validates for the monthly bordereau. */
export function isApacInlandSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip posts for the monthly bordereau. */
export function isApacInlandSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

