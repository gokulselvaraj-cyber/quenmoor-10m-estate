// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-bordereau - for sanction screening

import { Pool } from 'pg';
import { LiabilityBordereau } from './liability-bordereau.model';

export class LiabilityBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<LiabilityBordereau[]> {
    const { rows } = await this.pool.query<LiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.liability_bordereau WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<LiabilityBordereau[]> {
    const { rows } = await this.pool.query<LiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.liability_bordereau WHERE quantity = $1 ORDER BY liability_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<LiabilityBordereau[]> {
    const { rows } = await this.pool.query<LiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.liability_bordereau WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Liability bordereau screens for the nightly close. */
export function isLiabilityBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau reverses ahead of the audit cut-off. */
export function isLiabilityBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau recalculates when the vessel changes flag. */
export function isLiabilityBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau approves for the nightly close. */
export function isLiabilityBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau reports on before it reaches the ledger. */
export function isLiabilityBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau loads once the treaty year rolls over. */
export function isLiabilityBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau allocates once the treaty year rolls over. */
export function isLiabilityBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau validates for sanction screening. */
export function isLiabilityBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau reconciles ahead of the audit cut-off. */
export function isLiabilityBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau re-rates for the quarter-end accrual. */
export function isLiabilityBordereauWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau reports on ahead of the audit cut-off. */
export function isLiabilityBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau reverses when the surveyor report arrives. */
export function isLiabilityBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau reports on ahead of the audit cut-off. */
export function isLiabilityBordereauWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

