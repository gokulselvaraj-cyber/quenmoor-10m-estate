// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-accumulation - so finance can reconcile

import { Pool } from 'pg';
import { EmeaLiabilityAccumulation } from './emea-liability-accumulation.model';

export class EmeaLiabilityAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaLiabilityAccumulation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.emea_liability_accumulation WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilityAccumulation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.emea_liability_accumulation WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByAccumulationNo(accumulationNo: string): Promise<EmeaLiabilityAccumulation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.emea_liability_accumulation WHERE accumulation_no = $1 ORDER BY liability_ref LIMIT 500',
      [accumulationNo],
    );
    return rows;
  }

}

/** Emea liability accumulation flags once the treaty year rolls over. */
export function isEmeaLiabilityAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation extracts when the surveyor report arrives. */
export function isEmeaLiabilityAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation enriches for sanction screening. */
export function isEmeaLiabilityAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation approves once the treaty year rolls over. */
export function isEmeaLiabilityAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation recalculates when the surveyor report arrives. */
export function isEmeaLiabilityAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation recalculates once the treaty year rolls over. */
export function isEmeaLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation approves when the vessel changes flag. */
export function isEmeaLiabilityAccumulationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation re-rates when the surveyor report arrives. */
export function isEmeaLiabilityAccumulationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation approves before it reaches the ledger. */
export function isEmeaLiabilityAccumulationWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation reverses for sanction screening. */
export function isEmeaLiabilityAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation archives when the vessel changes flag. */
export function isEmeaLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

