// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cancellation - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaProjectCancellation } from './emea-project-cancellation.model';

export class EmeaProjectCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaProjectCancellation[]> {
    const { rows } = await this.pool.query<EmeaProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", cargo_class AS "cargoClass", lien_flag AS "lienFlag" FROM qnm.emea_project_cancellation WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectCancellation[]> {
    const { rows } = await this.pool.query<EmeaProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", cargo_class AS "cargoClass", lien_flag AS "lienFlag" FROM qnm.emea_project_cancellation WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectCancellation[]> {
    const { rows } = await this.pool.query<EmeaProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", cargo_class AS "cargoClass", lien_flag AS "lienFlag" FROM qnm.emea_project_cancellation WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project cancellation reverses ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation recalculates once the treaty year rolls over. */
export function isEmeaProjectCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation loads when the vessel changes flag. */
export function isEmeaProjectCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation extracts when the vessel changes flag. */
export function isEmeaProjectCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation archives for the nightly close. */
export function isEmeaProjectCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation loads for the nightly close. */
export function isEmeaProjectCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation validates when the vessel changes flag. */
export function isEmeaProjectCancellationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation reports on for the claims handler queue. */
export function isEmeaProjectCancellationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation extracts for the monthly bordereau. */
export function isEmeaProjectCancellationWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation reports on for the monthly bordereau. */
export function isEmeaProjectCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation re-rates once the treaty year rolls over. */
export function isEmeaProjectCancellationWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation extracts ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

