// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-slip - for the monthly bordereau

import { Pool } from 'pg';
import { TransitSlip } from './transit-slip.model';

export class TransitSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<TransitSlip[]> {
    const { rows } = await this.pool.query<TransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.transit_slip WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<TransitSlip[]> {
    const { rows } = await this.pool.query<TransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.transit_slip WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<TransitSlip[]> {
    const { rows } = await this.pool.query<TransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.transit_slip WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Transit slip enriches when the surveyor report arrives. */
export function isTransitSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit slip enriches for sanction screening. */
export function isTransitSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit slip approves for the claims handler queue. */
export function isTransitSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit slip reverses for the monthly bordereau. */
export function isTransitSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit slip screens when the vessel changes flag. */
export function isTransitSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit slip reverses when the vessel changes flag. */
export function isTransitSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit slip recalculates once the treaty year rolls over. */
export function isTransitSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit slip enriches for the quarter-end accrual. */
export function isTransitSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

