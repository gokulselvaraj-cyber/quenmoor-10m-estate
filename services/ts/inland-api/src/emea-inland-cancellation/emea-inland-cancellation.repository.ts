// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cancellation - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandCancellation } from './emea-inland-cancellation.model';

export class EmeaInlandCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandCancellation[]> {
    const { rows } = await this.pool.query<EmeaInlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.emea_inland_cancellation WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<EmeaInlandCancellation[]> {
    const { rows } = await this.pool.query<EmeaInlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.emea_inland_cancellation WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaInlandCancellation[]> {
    const { rows } = await this.pool.query<EmeaInlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.emea_inland_cancellation WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Emea inland cancellation allocates before it reaches the ledger. */
export function isEmeaInlandCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation flags for the claims handler queue. */
export function isEmeaInlandCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation posts before it reaches the ledger. */
export function isEmeaInlandCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation extracts ahead of the audit cut-off. */
export function isEmeaInlandCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation allocates for sanction screening. */
export function isEmeaInlandCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation screens once the treaty year rolls over. */
export function isEmeaInlandCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

