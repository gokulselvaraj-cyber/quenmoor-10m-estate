// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cancellation - for sanction screening

import { Pool } from 'pg';
import { EmeaReinsuranceCancellation } from './emea-reinsurance-cancellation.model';

export class EmeaReinsuranceCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_cancellation WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<EmeaReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_cancellation WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_cancellation WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea reinsurance cancellation enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation allocates after the broker amends the slip. */
export function isEmeaReinsuranceCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation extracts after the broker amends the slip. */
export function isEmeaReinsuranceCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation extracts when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation approves once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation loads so finance can reconcile. */
export function isEmeaReinsuranceCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

