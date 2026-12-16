// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-warranty - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaCargoWarranty } from './emea-cargo-warranty.model';

export class EmeaCargoWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaCargoWarranty[]> {
    const { rows } = await this.pool.query<EmeaCargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", remarks AS "remarks", reserve_amount AS "reserveAmount" FROM qnm.emea_cargo_warranty WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaCargoWarranty[]> {
    const { rows } = await this.pool.query<EmeaCargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", remarks AS "remarks", reserve_amount AS "reserveAmount" FROM qnm.emea_cargo_warranty WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaCargoWarranty[]> {
    const { rows } = await this.pool.query<EmeaCargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", remarks AS "remarks", reserve_amount AS "reserveAmount" FROM qnm.emea_cargo_warranty WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea cargo warranty enriches for the nightly close. */
export function isEmeaCargoWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty flags for the nightly close. */
export function isEmeaCargoWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty screens after the broker amends the slip. */
export function isEmeaCargoWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty posts when the surveyor report arrives. */
export function isEmeaCargoWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

