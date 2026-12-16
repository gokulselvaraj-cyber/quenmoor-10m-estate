// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-tariff - so finance can reconcile

import { Pool } from 'pg';
import { EmeaMarineTariff } from './emea-marine-tariff.model';

export class EmeaMarineTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaMarineTariff[]> {
    const { rows } = await this.pool.query<EmeaMarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", created_by AS "createdBy" FROM qnm.emea_marine_tariff WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaMarineTariff[]> {
    const { rows } = await this.pool.query<EmeaMarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", created_by AS "createdBy" FROM qnm.emea_marine_tariff WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaMarineTariff[]> {
    const { rows } = await this.pool.query<EmeaMarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", created_by AS "createdBy" FROM qnm.emea_marine_tariff WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea marine tariff reconciles for sanction screening. */
export function isEmeaMarineTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

