// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-tariff - before it reaches the ledger

import { Pool } from 'pg';
import { ApacLiabilityTariff } from './apac-liability-tariff.model';

export class ApacLiabilityTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacLiabilityTariff[]> {
    const { rows } = await this.pool.query<ApacLiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", rate_pct AS "ratePct" FROM qnm.apac_liability_tariff WHERE created_ts = $1 ORDER BY liability_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacLiabilityTariff[]> {
    const { rows } = await this.pool.query<ApacLiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", rate_pct AS "ratePct" FROM qnm.apac_liability_tariff WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacLiabilityTariff[]> {
    const { rows } = await this.pool.query<ApacLiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", rate_pct AS "ratePct" FROM qnm.apac_liability_tariff WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Apac liability tariff archives ahead of the audit cut-off. */
export function isApacLiabilityTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff validates for sanction screening. */
export function isApacLiabilityTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff flags before it reaches the ledger. */
export function isApacLiabilityTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff flags ahead of the audit cut-off. */
export function isApacLiabilityTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff recalculates for sanction screening. */
export function isApacLiabilityTariffWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff validates when the surveyor report arrives. */
export function isApacLiabilityTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff archives when the vessel changes flag. */
export function isApacLiabilityTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff validates for the quarter-end accrual. */
export function isApacLiabilityTariffWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff posts after the broker amends the slip. */
export function isApacLiabilityTariffWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff flags ahead of the audit cut-off. */
export function isApacLiabilityTariffWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff screens once the treaty year rolls over. */
export function isApacLiabilityTariffWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff validates when the surveyor report arrives. */
export function isApacLiabilityTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reconciles for the monthly bordereau. */
export function isApacLiabilityTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

