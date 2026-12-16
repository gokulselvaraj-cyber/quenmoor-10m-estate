// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-carrier - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaCargoCarrier } from './emea-cargo-carrier.model';

export class EmeaCargoCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCarrierNo(carrierNo: string): Promise<EmeaCargoCarrier[]> {
    const { rows } = await this.pool.query<EmeaCargoCarrier>(
      'SELECT carrier_no AS "carrierNo", cargo_ref AS "cargoRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_cargo_carrier WHERE carrier_no = $1 ORDER BY cargo_ref LIMIT 500',
      [carrierNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaCargoCarrier[]> {
    const { rows } = await this.pool.query<EmeaCargoCarrier>(
      'SELECT carrier_no AS "carrierNo", cargo_ref AS "cargoRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_cargo_carrier WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoCarrier[]> {
    const { rows } = await this.pool.query<EmeaCargoCarrier>(
      'SELECT carrier_no AS "carrierNo", cargo_ref AS "cargoRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_cargo_carrier WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea cargo carrier reverses before it reaches the ledger. */
export function isEmeaCargoCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier posts ahead of the audit cut-off. */
export function isEmeaCargoCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier reports on after the broker amends the slip. */
export function isEmeaCargoCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier loads after the broker amends the slip. */
export function isEmeaCargoCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier posts ahead of the audit cut-off. */
export function isEmeaCargoCarrierWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier posts for sanction screening. */
export function isEmeaCargoCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

