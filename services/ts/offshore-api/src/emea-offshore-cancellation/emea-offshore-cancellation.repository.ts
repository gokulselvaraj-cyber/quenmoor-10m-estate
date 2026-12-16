// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cancellation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaOffshoreCancellation } from './emea-offshore-cancellation.model';

export class EmeaOffshoreCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreCancellation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCancellation>(
      'SELECT cancellation_no AS "cancellationNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", line_count AS "lineCount" FROM qnm.emea_offshore_cancellation WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaOffshoreCancellation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCancellation>(
      'SELECT cancellation_no AS "cancellationNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", line_count AS "lineCount" FROM qnm.emea_offshore_cancellation WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreCancellation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCancellation>(
      'SELECT cancellation_no AS "cancellationNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", line_count AS "lineCount" FROM qnm.emea_offshore_cancellation WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore cancellation enriches after the broker amends the slip. */
export function isEmeaOffshoreCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation screens once the treaty year rolls over. */
export function isEmeaOffshoreCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation reports on after the broker amends the slip. */
export function isEmeaOffshoreCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation recalculates for the monthly bordereau. */
export function isEmeaOffshoreCancellationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation allocates so finance can reconcile. */
export function isEmeaOffshoreCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation extracts before it reaches the ledger. */
export function isEmeaOffshoreCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation reports on for the monthly bordereau. */
export function isEmeaOffshoreCancellationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation enriches for sanction screening. */
export function isEmeaOffshoreCancellationWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation reconciles for the nightly close. */
export function isEmeaOffshoreCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation re-rates when the vessel changes flag. */
export function isEmeaOffshoreCancellationWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

