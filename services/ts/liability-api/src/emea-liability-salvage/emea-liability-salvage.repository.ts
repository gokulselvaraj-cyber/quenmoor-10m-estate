// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-salvage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaLiabilitySalvage } from './emea-liability-salvage.model';

export class EmeaLiabilitySalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilitySalvage[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_liability_salvage WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilitySalvage[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_liability_salvage WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaLiabilitySalvage[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_liability_salvage WHERE line_count = $1 ORDER BY liability_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Emea liability salvage extracts so finance can reconcile. */
export function isEmeaLiabilitySalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage screens ahead of the audit cut-off. */
export function isEmeaLiabilitySalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage reports on once the treaty year rolls over. */
export function isEmeaLiabilitySalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability salvage approves ahead of the audit cut-off. */
export function isEmeaLiabilitySalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage extracts for the quarter-end accrual. */
export function isEmeaLiabilitySalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage posts when the vessel changes flag. */
export function isEmeaLiabilitySalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage loads for sanction screening. */
export function isEmeaLiabilitySalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

