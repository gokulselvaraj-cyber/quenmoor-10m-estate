// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-tariff - when the vessel changes flag

import { Pool } from 'pg';
import { ApacProjectTariff } from './apac-project-tariff.model';

export class ApacProjectTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacProjectTariff[]> {
    const { rows } = await this.pool.query<ApacProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", vessel_name AS "vesselName", container_count AS "containerCount" FROM qnm.apac_project_tariff WHERE container_count = $1 ORDER BY project_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<ApacProjectTariff[]> {
    const { rows } = await this.pool.query<ApacProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", vessel_name AS "vesselName", container_count AS "containerCount" FROM qnm.apac_project_tariff WHERE container_count = $1 ORDER BY project_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacProjectTariff[]> {
    const { rows } = await this.pool.query<ApacProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", vessel_name AS "vesselName", container_count AS "containerCount" FROM qnm.apac_project_tariff WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac project tariff reverses after the broker amends the slip. */
export function isApacProjectTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff validates ahead of the audit cut-off. */
export function isApacProjectTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff reports on for the nightly close. */
export function isApacProjectTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff validates for sanction screening. */
export function isApacProjectTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff extracts before it reaches the ledger. */
export function isApacProjectTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project tariff archives once the treaty year rolls over. */
export function isApacProjectTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff reconciles for the nightly close. */
export function isApacProjectTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff posts after the broker amends the slip. */
export function isApacProjectTariffWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff screens so finance can reconcile. */
export function isApacProjectTariffWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project tariff validates for the claims handler queue. */
export function isApacProjectTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff posts for the monthly bordereau. */
export function isApacProjectTariffWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

