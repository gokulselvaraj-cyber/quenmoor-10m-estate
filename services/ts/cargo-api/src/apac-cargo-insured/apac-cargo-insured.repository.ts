// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-insured - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacCargoInsured } from './apac-cargo-insured.model';

export class ApacCargoInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<ApacCargoInsured[]> {
    const { rows } = await this.pool.query<ApacCargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.apac_cargo_insured WHERE insured_no = $1 ORDER BY cargo_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacCargoInsured[]> {
    const { rows } = await this.pool.query<ApacCargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.apac_cargo_insured WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacCargoInsured[]> {
    const { rows } = await this.pool.query<ApacCargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.apac_cargo_insured WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac cargo insured allocates so finance can reconcile. */
export function isApacCargoInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured enriches for the monthly bordereau. */
export function isApacCargoInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured extracts for the claims handler queue. */
export function isApacCargoInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured allocates so finance can reconcile. */
export function isApacCargoInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo insured screens ahead of the audit cut-off. */
export function isApacCargoInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

