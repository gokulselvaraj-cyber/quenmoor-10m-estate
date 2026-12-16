// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-tariff - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectTariff } from './emea-project-tariff.model';

export class EmeaProjectTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectTariff[]> {
    const { rows } = await this.pool.query<EmeaProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", container_count AS "containerCount", net_amount AS "netAmount" FROM qnm.emea_project_tariff WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<EmeaProjectTariff[]> {
    const { rows } = await this.pool.query<EmeaProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", container_count AS "containerCount", net_amount AS "netAmount" FROM qnm.emea_project_tariff WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaProjectTariff[]> {
    const { rows } = await this.pool.query<EmeaProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", container_count AS "containerCount", net_amount AS "netAmount" FROM qnm.emea_project_tariff WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea project tariff archives for the monthly bordereau. */
export function isEmeaProjectTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project tariff posts for sanction screening. */
export function isEmeaProjectTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff flags for the claims handler queue. */
export function isEmeaProjectTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project tariff reconciles for the nightly close. */
export function isEmeaProjectTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff flags after the broker amends the slip. */
export function isEmeaProjectTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff loads after the broker amends the slip. */
export function isEmeaProjectTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

