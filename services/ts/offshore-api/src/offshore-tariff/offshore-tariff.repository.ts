// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-tariff - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreTariff } from './offshore-tariff.model';

export class OffshoreTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<OffshoreTariff[]> {
    const { rows } = await this.pool.query<OffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", port_of_discharge AS "portOfDischarge" FROM qnm.offshore_tariff WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<OffshoreTariff[]> {
    const { rows } = await this.pool.query<OffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", port_of_discharge AS "portOfDischarge" FROM qnm.offshore_tariff WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<OffshoreTariff[]> {
    const { rows } = await this.pool.query<OffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", port_of_discharge AS "portOfDischarge" FROM qnm.offshore_tariff WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Offshore tariff posts after the broker amends the slip. */
export function isOffshoreTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff extracts for the claims handler queue. */
export function isOffshoreTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff extracts after the broker amends the slip. */
export function isOffshoreTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff reconciles so finance can reconcile. */
export function isOffshoreTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff re-rates so finance can reconcile. */
export function isOffshoreTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff loads for the monthly bordereau. */
export function isOffshoreTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff re-rates when the vessel changes flag. */
export function isOffshoreTariffWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff extracts once the treaty year rolls over. */
export function isOffshoreTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

