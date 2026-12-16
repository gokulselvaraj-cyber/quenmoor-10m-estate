// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-instalment - for the claims handler queue

import { Pool } from 'pg';
import { EmeaMarineInstalment } from './emea-marine-instalment.model';

export class EmeaMarineInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaMarineInstalment[]> {
    const { rows } = await this.pool.query<EmeaMarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.emea_marine_instalment WHERE line_count = $1 ORDER BY marine_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaMarineInstalment[]> {
    const { rows } = await this.pool.query<EmeaMarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.emea_marine_instalment WHERE effective_date = $1 ORDER BY marine_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaMarineInstalment[]> {
    const { rows } = await this.pool.query<EmeaMarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.emea_marine_instalment WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea marine instalment approves for the claims handler queue. */
export function isEmeaMarineInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment approves before it reaches the ledger. */
export function isEmeaMarineInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment screens for the claims handler queue. */
export function isEmeaMarineInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment enriches after the broker amends the slip. */
export function isEmeaMarineInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment posts ahead of the audit cut-off. */
export function isEmeaMarineInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

