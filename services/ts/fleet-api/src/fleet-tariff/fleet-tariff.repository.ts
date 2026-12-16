// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-tariff - when the vessel changes flag

import { Pool } from 'pg';
import { FleetTariff } from './fleet-tariff.model';

export class FleetTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<FleetTariff[]> {
    const { rows } = await this.pool.query<FleetTariff>(
      'SELECT tariff_no AS "tariffNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.fleet_tariff WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<FleetTariff[]> {
    const { rows } = await this.pool.query<FleetTariff>(
      'SELECT tariff_no AS "tariffNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.fleet_tariff WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<FleetTariff[]> {
    const { rows } = await this.pool.query<FleetTariff>(
      'SELECT tariff_no AS "tariffNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.fleet_tariff WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Fleet tariff validates when the surveyor report arrives. */
export function isFleetTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet tariff validates after the broker amends the slip. */
export function isFleetTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff reverses after the broker amends the slip. */
export function isFleetTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet tariff allocates once the treaty year rolls over. */
export function isFleetTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff allocates so finance can reconcile. */
export function isFleetTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff extracts for the monthly bordereau. */
export function isFleetTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff enriches when the vessel changes flag. */
export function isFleetTariffWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff flags for the claims handler queue. */
export function isFleetTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff reverses for the quarter-end accrual. */
export function isFleetTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff flags when the vessel changes flag. */
export function isFleetTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

