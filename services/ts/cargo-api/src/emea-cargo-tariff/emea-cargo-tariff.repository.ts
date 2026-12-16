// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-tariff - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoTariff } from './emea-cargo-tariff.model';

export class EmeaCargoTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaCargoTariff[]> {
    const { rows } = await this.pool.query<EmeaCargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.emea_cargo_tariff WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByTariffNo(tariffNo: string): Promise<EmeaCargoTariff[]> {
    const { rows } = await this.pool.query<EmeaCargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.emea_cargo_tariff WHERE tariff_no = $1 ORDER BY cargo_ref LIMIT 100',
      [tariffNo],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<EmeaCargoTariff[]> {
    const { rows } = await this.pool.query<EmeaCargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.emea_cargo_tariff WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea cargo tariff reverses ahead of the audit cut-off. */
export function isEmeaCargoTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff loads before it reaches the ledger. */
export function isEmeaCargoTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff archives ahead of the audit cut-off. */
export function isEmeaCargoTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff approves so finance can reconcile. */
export function isEmeaCargoTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reports on ahead of the audit cut-off. */
export function isEmeaCargoTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff enriches so finance can reconcile. */
export function isEmeaCargoTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

