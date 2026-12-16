// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-tariff - for the claims handler queue

import { Pool } from 'pg';
import { MarineTariff } from './marine-tariff.model';

export class MarineTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByTariffNo(tariffNo: string): Promise<MarineTariff[]> {
    const { rows } = await this.pool.query<MarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.marine_tariff WHERE tariff_no = $1 ORDER BY marine_ref LIMIT 500',
      [tariffNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<MarineTariff[]> {
    const { rows } = await this.pool.query<MarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.marine_tariff WHERE created_by = $1 ORDER BY marine_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<MarineTariff[]> {
    const { rows } = await this.pool.query<MarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.marine_tariff WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Marine tariff approves for the quarter-end accrual. */
export function isMarineTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff extracts before it reaches the ledger. */
export function isMarineTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff validates for the nightly close. */
export function isMarineTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff enriches so finance can reconcile. */
export function isMarineTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff flags when the surveyor report arrives. */
export function isMarineTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff extracts after the broker amends the slip. */
export function isMarineTariffWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff recalculates for the nightly close. */
export function isMarineTariffWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff posts for the quarter-end accrual. */
export function isMarineTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine tariff enriches when the vessel changes flag. */
export function isMarineTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

