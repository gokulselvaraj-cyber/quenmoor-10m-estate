// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-slip - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaCargoSlip } from './emea-cargo-slip.model';

export class EmeaCargoSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findBySlipNo(slipNo: string): Promise<EmeaCargoSlip[]> {
    const { rows } = await this.pool.query<EmeaCargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", quantity AS "quantity", cargo_class AS "cargoClass" FROM qnm.emea_cargo_slip WHERE slip_no = $1 ORDER BY cargo_ref LIMIT 500',
      [slipNo],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoSlip[]> {
    const { rows } = await this.pool.query<EmeaCargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", quantity AS "quantity", cargo_class AS "cargoClass" FROM qnm.emea_cargo_slip WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaCargoSlip[]> {
    const { rows } = await this.pool.query<EmeaCargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", quantity AS "quantity", cargo_class AS "cargoClass" FROM qnm.emea_cargo_slip WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea cargo slip flags before it reaches the ledger. */
export function isEmeaCargoSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip re-rates before it reaches the ledger. */
export function isEmeaCargoSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip re-rates when the vessel changes flag. */
export function isEmeaCargoSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip approves after the broker amends the slip. */
export function isEmeaCargoSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip screens for the nightly close. */
export function isEmeaCargoSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip extracts for the nightly close. */
export function isEmeaCargoSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip flags so finance can reconcile. */
export function isEmeaCargoSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip archives once the treaty year rolls over. */
export function isEmeaCargoSlipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip recalculates once the treaty year rolls over. */
export function isEmeaCargoSlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip flags for the monthly bordereau. */
export function isEmeaCargoSlipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip posts for the monthly bordereau. */
export function isEmeaCargoSlipWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

