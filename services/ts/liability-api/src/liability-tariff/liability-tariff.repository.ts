// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-tariff - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityTariff } from './liability-tariff.model';

export class LiabilityTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<LiabilityTariff[]> {
    const { rows } = await this.pool.query<LiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", port_of_discharge AS "portOfDischarge" FROM qnm.liability_tariff WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByTariffNo(tariffNo: string): Promise<LiabilityTariff[]> {
    const { rows } = await this.pool.query<LiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", port_of_discharge AS "portOfDischarge" FROM qnm.liability_tariff WHERE tariff_no = $1 ORDER BY liability_ref LIMIT 100',
      [tariffNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<LiabilityTariff[]> {
    const { rows } = await this.pool.query<LiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", port_of_discharge AS "portOfDischarge" FROM qnm.liability_tariff WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Liability tariff reports on once the treaty year rolls over. */
export function isLiabilityTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff re-rates when the surveyor report arrives. */
export function isLiabilityTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff reverses so finance can reconcile. */
export function isLiabilityTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff approves once the treaty year rolls over. */
export function isLiabilityTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff loads when the vessel changes flag. */
export function isLiabilityTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff re-rates for sanction screening. */
export function isLiabilityTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

