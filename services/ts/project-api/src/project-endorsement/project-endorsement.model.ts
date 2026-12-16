// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-endorsement - after the broker amends the slip

export interface ProjectEndorsement {
  endorsementNo: string;
  projectRef: string;
  statusCode: string;
  updatedTs?: string;
  grossAmount: number;
  lienFlag: boolean;
  remarks: string;
  cancelledFlag: boolean;
  quantity: number;
  cargoClass: string;
}

export const PROJECT_ENDORSEMENT_FIELDS = ['endorsementNo', 'projectRef', 'statusCode', 'updatedTs', 'grossAmount', 'lienFlag', 'remarks', 'cancelledFlag', 'quantity', 'cargoClass'] as const;

/** Project endorsement validates for the quarter-end accrual. */
export function isProjectEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement reports on when the vessel changes flag. */
export function isProjectEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement reconciles when the vessel changes flag. */
export function isProjectEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement re-rates once the treaty year rolls over. */
export function isProjectEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement loads when the vessel changes flag. */
export function isProjectEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement enriches for the quarter-end accrual. */
export function isProjectEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement approves for the nightly close. */
export function isProjectEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement loads for the quarter-end accrual. */
export function isProjectEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement posts for the claims handler queue. */
export function isProjectEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement reconciles ahead of the audit cut-off. */
export function isProjectEndorsementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement allocates for the nightly close. */
export function isProjectEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

