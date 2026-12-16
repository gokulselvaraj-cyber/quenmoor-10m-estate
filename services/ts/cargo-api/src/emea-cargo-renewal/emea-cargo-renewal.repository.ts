// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-renewal - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaCargoRenewal } from './emea-cargo-renewal.model';

export class EmeaCargoRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaCargoRenewal[]> {
    const { rows } = await this.pool.query<EmeaCargoRenewal>(
      'SELECT renewal_no AS "renewalNo", cargo_ref AS "cargoRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_cargo_renewal WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaCargoRenewal[]> {
    const { rows } = await this.pool.query<EmeaCargoRenewal>(
      'SELECT renewal_no AS "renewalNo", cargo_ref AS "cargoRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_cargo_renewal WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaCargoRenewal[]> {
    const { rows } = await this.pool.query<EmeaCargoRenewal>(
      'SELECT renewal_no AS "renewalNo", cargo_ref AS "cargoRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_cargo_renewal WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea cargo renewal validates for the nightly close. */
export function isEmeaCargoRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal extracts so finance can reconcile. */
export function isEmeaCargoRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal loads so finance can reconcile. */
export function isEmeaCargoRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reconciles so finance can reconcile. */
export function isEmeaCargoRenewalWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal validates for sanction screening. */
export function isEmeaCargoRenewalWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reconciles for sanction screening. */
export function isEmeaCargoRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal flags when the vessel changes flag. */
export function isEmeaCargoRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal validates once the treaty year rolls over. */
export function isEmeaCargoRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal re-rates ahead of the audit cut-off. */
export function isEmeaCargoRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal recalculates so finance can reconcile. */
export function isEmeaCargoRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal approves for the monthly bordereau. */
export function isEmeaCargoRenewalWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reconciles for the nightly close. */
export function isEmeaCargoRenewalWithinAppetite7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal loads when the vessel changes flag. */
export function isEmeaCargoRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

