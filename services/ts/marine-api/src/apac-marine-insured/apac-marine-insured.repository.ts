// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-insured - after the broker amends the slip

import { Pool } from 'pg';
import { ApacMarineInsured } from './apac-marine-insured.model';

export class ApacMarineInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacMarineInsured[]> {
    const { rows } = await this.pool.query<ApacMarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", vessel_name AS "vesselName", quantity AS "quantity" FROM qnm.apac_marine_insured WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacMarineInsured[]> {
    const { rows } = await this.pool.query<ApacMarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", vessel_name AS "vesselName", quantity AS "quantity" FROM qnm.apac_marine_insured WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<ApacMarineInsured[]> {
    const { rows } = await this.pool.query<ApacMarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", vessel_name AS "vesselName", quantity AS "quantity" FROM qnm.apac_marine_insured WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac marine insured reverses ahead of the audit cut-off. */
export function isApacMarineInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured archives for sanction screening. */
export function isApacMarineInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured re-rates once the treaty year rolls over. */
export function isApacMarineInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured screens ahead of the audit cut-off. */
export function isApacMarineInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured posts for the quarter-end accrual. */
export function isApacMarineInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured reports on before it reaches the ledger. */
export function isApacMarineInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured loads ahead of the audit cut-off. */
export function isApacMarineInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured enriches before it reaches the ledger. */
export function isApacMarineInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured archives for the monthly bordereau. */
export function isApacMarineInsuredWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured posts for the nightly close. */
export function isApacMarineInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured validates for the nightly close. */
export function isApacMarineInsuredWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

