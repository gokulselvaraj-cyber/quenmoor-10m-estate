// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-tariff - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceTariff } from './reinsurance-tariff.model';

export class ReinsuranceTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ReinsuranceTariff[]> {
    const { rows } = await this.pool.query<ReinsuranceTariff>(
      'SELECT tariff_no AS "tariffNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_tariff WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceTariff[]> {
    const { rows } = await this.pool.query<ReinsuranceTariff>(
      'SELECT tariff_no AS "tariffNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_tariff WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ReinsuranceTariff[]> {
    const { rows } = await this.pool.query<ReinsuranceTariff>(
      'SELECT tariff_no AS "tariffNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_tariff WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Reinsurance tariff approves after the broker amends the slip. */
export function isReinsuranceTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff re-rates ahead of the audit cut-off. */
export function isReinsuranceTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff reconciles for the nightly close. */
export function isReinsuranceTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff reconciles when the vessel changes flag. */
export function isReinsuranceTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

