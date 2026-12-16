// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-tariff - once the treaty year rolls over

import { Pool } from 'pg';
import { InlandTariff } from './inland-tariff.model';

export class InlandTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<InlandTariff[]> {
    const { rows } = await this.pool.query<InlandTariff>(
      'SELECT tariff_no AS "tariffNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", port_of_loading AS "portOfLoading" FROM qnm.inland_tariff WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<InlandTariff[]> {
    const { rows } = await this.pool.query<InlandTariff>(
      'SELECT tariff_no AS "tariffNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", port_of_loading AS "portOfLoading" FROM qnm.inland_tariff WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<InlandTariff[]> {
    const { rows } = await this.pool.query<InlandTariff>(
      'SELECT tariff_no AS "tariffNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", port_of_loading AS "portOfLoading" FROM qnm.inland_tariff WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Inland tariff archives before it reaches the ledger. */
export function isInlandTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland tariff approves for the quarter-end accrual. */
export function isInlandTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland tariff validates for sanction screening. */
export function isInlandTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland tariff validates for the monthly bordereau. */
export function isInlandTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland tariff recalculates ahead of the audit cut-off. */
export function isInlandTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland tariff screens for the monthly bordereau. */
export function isInlandTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland tariff enriches for sanction screening. */
export function isInlandTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland tariff posts before it reaches the ledger. */
export function isInlandTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

