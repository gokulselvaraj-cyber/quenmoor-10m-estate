// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-bordereau - for the claims handler queue

import { Pool } from 'pg';
import { ApacOffshoreBordereau } from './apac-offshore-bordereau.model';

export class ApacOffshoreBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreBordereau[]> {
    const { rows } = await this.pool.query<ApacOffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", treaty_ref AS "treatyRef", settlement_date AS "settlementDate" FROM qnm.apac_offshore_bordereau WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacOffshoreBordereau[]> {
    const { rows } = await this.pool.query<ApacOffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", treaty_ref AS "treatyRef", settlement_date AS "settlementDate" FROM qnm.apac_offshore_bordereau WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacOffshoreBordereau[]> {
    const { rows } = await this.pool.query<ApacOffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", treaty_ref AS "treatyRef", settlement_date AS "settlementDate" FROM qnm.apac_offshore_bordereau WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac offshore bordereau recalculates for sanction screening. */
export function isApacOffshoreBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau validates for the claims handler queue. */
export function isApacOffshoreBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reports on ahead of the audit cut-off. */
export function isApacOffshoreBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads when the surveyor report arrives. */
export function isApacOffshoreBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau recalculates so finance can reconcile. */
export function isApacOffshoreBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau flags ahead of the audit cut-off. */
export function isApacOffshoreBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reverses for the nightly close. */
export function isApacOffshoreBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau allocates when the vessel changes flag. */
export function isApacOffshoreBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for the claims handler queue. */
export function isApacOffshoreBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau screens once the treaty year rolls over. */
export function isApacOffshoreBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau posts so finance can reconcile. */
export function isApacOffshoreBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau screens after the broker amends the slip. */
export function isApacOffshoreBordereauWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reports on for sanction screening. */
export function isApacOffshoreBordereauWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

