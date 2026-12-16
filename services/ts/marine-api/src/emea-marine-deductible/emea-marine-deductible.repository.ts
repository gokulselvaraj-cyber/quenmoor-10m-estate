// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-deductible - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineDeductible } from './emea-marine-deductible.model';

export class EmeaMarineDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaMarineDeductible[]> {
    const { rows } = await this.pool.query<EmeaMarineDeductible>(
      'SELECT deductible_no AS "deductibleNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", voyage_ref AS "voyageRef" FROM qnm.emea_marine_deductible WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByDeductibleNo(deductibleNo: string): Promise<EmeaMarineDeductible[]> {
    const { rows } = await this.pool.query<EmeaMarineDeductible>(
      'SELECT deductible_no AS "deductibleNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", voyage_ref AS "voyageRef" FROM qnm.emea_marine_deductible WHERE deductible_no = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineDeductible[]> {
    const { rows } = await this.pool.query<EmeaMarineDeductible>(
      'SELECT deductible_no AS "deductibleNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", voyage_ref AS "voyageRef" FROM qnm.emea_marine_deductible WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea marine deductible posts for the quarter-end accrual. */
export function isEmeaMarineDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible allocates once the treaty year rolls over. */
export function isEmeaMarineDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible allocates ahead of the audit cut-off. */
export function isEmeaMarineDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible allocates when the vessel changes flag. */
export function isEmeaMarineDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

