// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-tariff - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaReinsuranceTariff } from './emea-reinsurance-tariff.model';

export class EmeaReinsuranceTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaReinsuranceTariff[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceTariff>(
      'SELECT tariff_no AS "tariffNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_tariff WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaReinsuranceTariff[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceTariff>(
      'SELECT tariff_no AS "tariffNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_tariff WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaReinsuranceTariff[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceTariff>(
      'SELECT tariff_no AS "tariffNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_tariff WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea reinsurance tariff loads after the broker amends the slip. */
export function isEmeaReinsuranceTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff screens ahead of the audit cut-off. */
export function isEmeaReinsuranceTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff enriches for the nightly close. */
export function isEmeaReinsuranceTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff posts ahead of the audit cut-off. */
export function isEmeaReinsuranceTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff posts for the claims handler queue. */
export function isEmeaReinsuranceTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff re-rates so finance can reconcile. */
export function isEmeaReinsuranceTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

