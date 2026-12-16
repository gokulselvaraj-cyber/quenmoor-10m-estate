// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reconciliation - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaMarineReconciliation } from './emea-marine-reconciliation.model';

export class EmeaMarineReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaMarineReconciliation[]> {
    const { rows } = await this.pool.query<EmeaMarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", cargo_class AS "cargoClass", treaty_ref AS "treatyRef" FROM qnm.emea_marine_reconciliation WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<EmeaMarineReconciliation[]> {
    const { rows } = await this.pool.query<EmeaMarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", cargo_class AS "cargoClass", treaty_ref AS "treatyRef" FROM qnm.emea_marine_reconciliation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaMarineReconciliation[]> {
    const { rows } = await this.pool.query<EmeaMarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", cargo_class AS "cargoClass", treaty_ref AS "treatyRef" FROM qnm.emea_marine_reconciliation WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea marine reconciliation reports on for the nightly close. */
export function isEmeaMarineReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation extracts after the broker amends the slip. */
export function isEmeaMarineReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation reverses when the vessel changes flag. */
export function isEmeaMarineReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation flags when the surveyor report arrives. */
export function isEmeaMarineReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

