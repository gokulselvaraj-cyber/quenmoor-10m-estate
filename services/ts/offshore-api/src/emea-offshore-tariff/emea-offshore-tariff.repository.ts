// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-tariff - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaOffshoreTariff } from './emea-offshore-tariff.model';

export class EmeaOffshoreTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaOffshoreTariff[]> {
    const { rows } = await this.pool.query<EmeaOffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", cancelled_flag AS "cancelledFlag" FROM qnm.emea_offshore_tariff WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreTariff[]> {
    const { rows } = await this.pool.query<EmeaOffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", cancelled_flag AS "cancelledFlag" FROM qnm.emea_offshore_tariff WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreTariff[]> {
    const { rows } = await this.pool.query<EmeaOffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", cancelled_flag AS "cancelledFlag" FROM qnm.emea_offshore_tariff WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea offshore tariff validates when the vessel changes flag. */
export function isEmeaOffshoreTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff posts for the nightly close. */
export function isEmeaOffshoreTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff posts when the vessel changes flag. */
export function isEmeaOffshoreTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff screens when the vessel changes flag. */
export function isEmeaOffshoreTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff loads for the claims handler queue. */
export function isEmeaOffshoreTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff approves when the surveyor report arrives. */
export function isEmeaOffshoreTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reports on for sanction screening. */
export function isEmeaOffshoreTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff approves for the claims handler queue. */
export function isEmeaOffshoreTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff approves when the surveyor report arrives. */
export function isEmeaOffshoreTariffWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff extracts so finance can reconcile. */
export function isEmeaOffshoreTariffWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

