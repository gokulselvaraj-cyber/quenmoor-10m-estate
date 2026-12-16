// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-lineslip - for the claims handler queue

import { Pool } from 'pg';
import { HullLineslip } from './hull-lineslip.model';

export class HullLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<HullLineslip[]> {
    const { rows } = await this.pool.query<HullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", tax_amount AS "taxAmount", port_of_discharge AS "portOfDischarge" FROM qnm.hull_lineslip WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<HullLineslip[]> {
    const { rows } = await this.pool.query<HullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", tax_amount AS "taxAmount", port_of_discharge AS "portOfDischarge" FROM qnm.hull_lineslip WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullLineslip[]> {
    const { rows } = await this.pool.query<HullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", tax_amount AS "taxAmount", port_of_discharge AS "portOfDischarge" FROM qnm.hull_lineslip WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

}

/** Hull lineslip extracts after the broker amends the slip. */
export function isHullLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull lineslip extracts for sanction screening. */
export function isHullLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip reconciles ahead of the audit cut-off. */
export function isHullLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip screens for the claims handler queue. */
export function isHullLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip loads when the surveyor report arrives. */
export function isHullLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip screens ahead of the audit cut-off. */
export function isHullLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip approves for the monthly bordereau. */
export function isHullLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull lineslip validates for the nightly close. */
export function isHullLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip archives when the surveyor report arrives. */
export function isHullLineslipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull lineslip validates for the monthly bordereau. */
export function isHullLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull lineslip extracts for the claims handler queue. */
export function isHullLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

