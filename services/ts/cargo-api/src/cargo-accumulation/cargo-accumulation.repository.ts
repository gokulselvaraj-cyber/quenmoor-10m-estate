// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-accumulation - for the monthly bordereau

import { Pool } from 'pg';
import { CargoAccumulation } from './cargo-accumulation.model';

export class CargoAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<CargoAccumulation[]> {
    const { rows } = await this.pool.query<CargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", deductible_amount AS "deductibleAmount" FROM qnm.cargo_accumulation WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<CargoAccumulation[]> {
    const { rows } = await this.pool.query<CargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", deductible_amount AS "deductibleAmount" FROM qnm.cargo_accumulation WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<CargoAccumulation[]> {
    const { rows } = await this.pool.query<CargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", deductible_amount AS "deductibleAmount" FROM qnm.cargo_accumulation WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Cargo accumulation allocates for sanction screening. */
export function isCargoAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation posts for the monthly bordereau. */
export function isCargoAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation recalculates when the vessel changes flag. */
export function isCargoAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation loads when the vessel changes flag. */
export function isCargoAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation loads when the vessel changes flag. */
export function isCargoAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation screens before it reaches the ledger. */
export function isCargoAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation approves when the surveyor report arrives. */
export function isCargoAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation recalculates before it reaches the ledger. */
export function isCargoAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation screens for the nightly close. */
export function isCargoAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation allocates so finance can reconcile. */
export function isCargoAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

