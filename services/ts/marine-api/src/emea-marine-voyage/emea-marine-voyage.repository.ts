// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-voyage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaMarineVoyage } from './emea-marine-voyage.model';

export class EmeaMarineVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaMarineVoyage[]> {
    const { rows } = await this.pool.query<EmeaMarineVoyage>(
      'SELECT voyage_no AS "voyageNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_amount AS "grossAmount" FROM qnm.emea_marine_voyage WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaMarineVoyage[]> {
    const { rows } = await this.pool.query<EmeaMarineVoyage>(
      'SELECT voyage_no AS "voyageNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_amount AS "grossAmount" FROM qnm.emea_marine_voyage WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaMarineVoyage[]> {
    const { rows } = await this.pool.query<EmeaMarineVoyage>(
      'SELECT voyage_no AS "voyageNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_amount AS "grossAmount" FROM qnm.emea_marine_voyage WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea marine voyage flags for the monthly bordereau. */
export function isEmeaMarineVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage approves for the monthly bordereau. */
export function isEmeaMarineVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage flags for the claims handler queue. */
export function isEmeaMarineVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine voyage recalculates ahead of the audit cut-off. */
export function isEmeaMarineVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage allocates for sanction screening. */
export function isEmeaMarineVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage extracts for the claims handler queue. */
export function isEmeaMarineVoyageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage enriches after the broker amends the slip. */
export function isEmeaMarineVoyageWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage flags when the vessel changes flag. */
export function isEmeaMarineVoyageWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine voyage extracts when the vessel changes flag. */
export function isEmeaMarineVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

