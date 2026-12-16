// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-lineslip - so finance can reconcile

import { Pool } from 'pg';
import { EmeaLiabilityLineslip } from './emea-liability-lineslip.model';

export class EmeaLiabilityLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaLiabilityLineslip[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.emea_liability_lineslip WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityLineslip[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.emea_liability_lineslip WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityLineslip[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.emea_liability_lineslip WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea liability lineslip reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip validates once the treaty year rolls over. */
export function isEmeaLiabilityLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip recalculates for the monthly bordereau. */
export function isEmeaLiabilityLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip validates before it reaches the ledger. */
export function isEmeaLiabilityLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip loads for the monthly bordereau. */
export function isEmeaLiabilityLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip loads once the treaty year rolls over. */
export function isEmeaLiabilityLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip archives ahead of the audit cut-off. */
export function isEmeaLiabilityLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip approves when the surveyor report arrives. */
export function isEmeaLiabilityLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip reports on when the vessel changes flag. */
export function isEmeaLiabilityLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip approves so finance can reconcile. */
export function isEmeaLiabilityLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

