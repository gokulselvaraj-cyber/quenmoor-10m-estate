// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-tariff - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaFleetTariff } from './emea-fleet-tariff.model';

export class EmeaFleetTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaFleetTariff[]> {
    const { rows } = await this.pool.query<EmeaFleetTariff>(
      'SELECT tariff_no AS "tariffNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_tariff WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetTariff[]> {
    const { rows } = await this.pool.query<EmeaFleetTariff>(
      'SELECT tariff_no AS "tariffNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_tariff WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByTariffNo(tariffNo: string): Promise<EmeaFleetTariff[]> {
    const { rows } = await this.pool.query<EmeaFleetTariff>(
      'SELECT tariff_no AS "tariffNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_tariff WHERE tariff_no = $1 ORDER BY fleet_ref LIMIT 500',
      [tariffNo],
    );
    return rows;
  }

}

/** Emea fleet tariff loads when the vessel changes flag. */
export function isEmeaFleetTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff reports on when the surveyor report arrives. */
export function isEmeaFleetTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff enriches after the broker amends the slip. */
export function isEmeaFleetTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff posts for sanction screening. */
export function isEmeaFleetTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff archives after the broker amends the slip. */
export function isEmeaFleetTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff re-rates when the surveyor report arrives. */
export function isEmeaFleetTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff loads for the nightly close. */
export function isEmeaFleetTariffWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff approves for the claims handler queue. */
export function isEmeaFleetTariffWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff posts when the surveyor report arrives. */
export function isEmeaFleetTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff recalculates so finance can reconcile. */
export function isEmeaFleetTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff screens after the broker amends the slip. */
export function isEmeaFleetTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff re-rates when the vessel changes flag. */
export function isEmeaFleetTariffWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

