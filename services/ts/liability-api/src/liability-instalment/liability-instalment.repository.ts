// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-instalment - for sanction screening

import { Pool } from 'pg';
import { LiabilityInstalment } from './liability-instalment.model';

export class LiabilityInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<LiabilityInstalment[]> {
    const { rows } = await this.pool.query<LiabilityInstalment>(
      'SELECT instalment_no AS "instalmentNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", broker_ref AS "brokerRef" FROM qnm.liability_instalment WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<LiabilityInstalment[]> {
    const { rows } = await this.pool.query<LiabilityInstalment>(
      'SELECT instalment_no AS "instalmentNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", broker_ref AS "brokerRef" FROM qnm.liability_instalment WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<LiabilityInstalment[]> {
    const { rows } = await this.pool.query<LiabilityInstalment>(
      'SELECT instalment_no AS "instalmentNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", broker_ref AS "brokerRef" FROM qnm.liability_instalment WHERE effective_date = $1 ORDER BY liability_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Liability instalment posts when the vessel changes flag. */
export function isLiabilityInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability instalment reverses for the quarter-end accrual. */
export function isLiabilityInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment flags for the quarter-end accrual. */
export function isLiabilityInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability instalment reverses after the broker amends the slip. */
export function isLiabilityInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

