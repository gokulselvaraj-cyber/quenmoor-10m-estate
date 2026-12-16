// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-tariff - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaInlandTariff } from './emea-inland-tariff.model';

export class EmeaInlandTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaInlandTariff[]> {
    const { rows } = await this.pool.query<EmeaInlandTariff>(
      'SELECT tariff_no AS "tariffNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading" FROM qnm.emea_inland_tariff WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandTariff[]> {
    const { rows } = await this.pool.query<EmeaInlandTariff>(
      'SELECT tariff_no AS "tariffNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading" FROM qnm.emea_inland_tariff WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaInlandTariff[]> {
    const { rows } = await this.pool.query<EmeaInlandTariff>(
      'SELECT tariff_no AS "tariffNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading" FROM qnm.emea_inland_tariff WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea inland tariff reports on for the nightly close. */
export function isEmeaInlandTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff extracts for sanction screening. */
export function isEmeaInlandTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff reverses when the vessel changes flag. */
export function isEmeaInlandTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff recalculates when the surveyor report arrives. */
export function isEmeaInlandTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff re-rates so finance can reconcile. */
export function isEmeaInlandTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff posts after the broker amends the slip. */
export function isEmeaInlandTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff posts after the broker amends the slip. */
export function isEmeaInlandTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff loads for sanction screening. */
export function isEmeaInlandTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff reconciles for the quarter-end accrual. */
export function isEmeaInlandTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff archives after the broker amends the slip. */
export function isEmeaInlandTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

