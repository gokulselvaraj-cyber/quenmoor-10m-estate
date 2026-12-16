// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-bordereau - for sanction screening

import { Pool } from 'pg';
import { EmeaLiabilityBordereau } from './emea-liability-bordereau.model';

export class EmeaLiabilityBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaLiabilityBordereau[]> {
    const { rows } = await this.pool.query<EmeaLiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_liability_bordereau WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityBordereau[]> {
    const { rows } = await this.pool.query<EmeaLiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_liability_bordereau WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<EmeaLiabilityBordereau[]> {
    const { rows } = await this.pool.query<EmeaLiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_liability_bordereau WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea liability bordereau validates so finance can reconcile. */
export function isEmeaLiabilityBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau archives for sanction screening. */
export function isEmeaLiabilityBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau recalculates when the surveyor report arrives. */
export function isEmeaLiabilityBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau flags for the quarter-end accrual. */
export function isEmeaLiabilityBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau archives for the monthly bordereau. */
export function isEmeaLiabilityBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau validates for the quarter-end accrual. */
export function isEmeaLiabilityBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau reports on once the treaty year rolls over. */
export function isEmeaLiabilityBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau loads once the treaty year rolls over. */
export function isEmeaLiabilityBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau posts once the treaty year rolls over. */
export function isEmeaLiabilityBordereauWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau recalculates when the surveyor report arrives. */
export function isEmeaLiabilityBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau validates ahead of the audit cut-off. */
export function isEmeaLiabilityBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau flags once the treaty year rolls over. */
export function isEmeaLiabilityBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau approves ahead of the audit cut-off. */
export function isEmeaLiabilityBordereauWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

