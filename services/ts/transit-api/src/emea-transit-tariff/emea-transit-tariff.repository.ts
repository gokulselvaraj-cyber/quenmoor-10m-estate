// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-tariff - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaTransitTariff } from './emea-transit-tariff.model';

export class EmeaTransitTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaTransitTariff[]> {
    const { rows } = await this.pool.query<EmeaTransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", rate_pct AS "ratePct" FROM qnm.emea_transit_tariff WHERE created_by = $1 ORDER BY transit_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaTransitTariff[]> {
    const { rows } = await this.pool.query<EmeaTransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", rate_pct AS "ratePct" FROM qnm.emea_transit_tariff WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaTransitTariff[]> {
    const { rows } = await this.pool.query<EmeaTransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", rate_pct AS "ratePct" FROM qnm.emea_transit_tariff WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea transit tariff validates when the vessel changes flag. */
export function isEmeaTransitTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts so finance can reconcile. */
export function isEmeaTransitTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts for the nightly close. */
export function isEmeaTransitTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff enriches when the surveyor report arrives. */
export function isEmeaTransitTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff allocates before it reaches the ledger. */
export function isEmeaTransitTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts for the monthly bordereau. */
export function isEmeaTransitTariffWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts ahead of the audit cut-off. */
export function isEmeaTransitTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff validates so finance can reconcile. */
export function isEmeaTransitTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff approves for sanction screening. */
export function isEmeaTransitTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff screens after the broker amends the slip. */
export function isEmeaTransitTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff archives for the monthly bordereau. */
export function isEmeaTransitTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

