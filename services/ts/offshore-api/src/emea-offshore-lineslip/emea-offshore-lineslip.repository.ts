// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-lineslip - so finance can reconcile

import { Pool } from 'pg';
import { EmeaOffshoreLineslip } from './emea-offshore-lineslip.model';

export class EmeaOffshoreLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaOffshoreLineslip[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.emea_offshore_lineslip WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaOffshoreLineslip[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.emea_offshore_lineslip WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByQuantity2(quantity: number): Promise<EmeaOffshoreLineslip[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.emea_offshore_lineslip WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea offshore lineslip posts when the vessel changes flag. */
export function isEmeaOffshoreLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reconciles for the nightly close. */
export function isEmeaOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip allocates ahead of the audit cut-off. */
export function isEmeaOffshoreLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip posts for the claims handler queue. */
export function isEmeaOffshoreLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip extracts so finance can reconcile. */
export function isEmeaOffshoreLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip archives once the treaty year rolls over. */
export function isEmeaOffshoreLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip flags before it reaches the ledger. */
export function isEmeaOffshoreLineslipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip validates for the nightly close. */
export function isEmeaOffshoreLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip extracts when the surveyor report arrives. */
export function isEmeaOffshoreLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip approves for the nightly close. */
export function isEmeaOffshoreLineslipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

