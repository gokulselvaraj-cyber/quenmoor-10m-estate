// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-slip - for the claims handler queue

import { Pool } from 'pg';
import { EmeaMarineSlip } from './emea-marine-slip.model';

export class EmeaMarineSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findBySlipNo(slipNo: string): Promise<EmeaMarineSlip[]> {
    const { rows } = await this.pool.query<EmeaMarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", broker_ref AS "brokerRef" FROM qnm.emea_marine_slip WHERE slip_no = $1 ORDER BY marine_ref LIMIT 500',
      [slipNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaMarineSlip[]> {
    const { rows } = await this.pool.query<EmeaMarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", broker_ref AS "brokerRef" FROM qnm.emea_marine_slip WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<EmeaMarineSlip[]> {
    const { rows } = await this.pool.query<EmeaMarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", broker_ref AS "brokerRef" FROM qnm.emea_marine_slip WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea marine slip archives for the quarter-end accrual. */
export function isEmeaMarineSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine slip enriches so finance can reconcile. */
export function isEmeaMarineSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine slip loads for the quarter-end accrual. */
export function isEmeaMarineSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine slip reconciles once the treaty year rolls over. */
export function isEmeaMarineSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine slip flags ahead of the audit cut-off. */
export function isEmeaMarineSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine slip posts for the nightly close. */
export function isEmeaMarineSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

