// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-inspection - once the treaty year rolls over

import { ApacLiabilityInspection } from './apac-liability-inspection.model';
import { ApacLiabilityInspectionRepository } from './apac-liability-inspection.repository';

export class ApacLiabilityInspectionService {
  constructor(private readonly repo: ApacLiabilityInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacLiabilityInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac liability inspection enriches after the broker amends the slip. */
export function isApacLiabilityInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection archives before it reaches the ledger. */
export function isApacLiabilityInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability inspection extracts for the claims handler queue. */
export function isApacLiabilityInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reconciles for sanction screening. */
export function isApacLiabilityInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection allocates before it reaches the ledger. */
export function isApacLiabilityInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection extracts after the broker amends the slip. */
export function isApacLiabilityInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection validates once the treaty year rolls over. */
export function isApacLiabilityInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection posts after the broker amends the slip. */
export function isApacLiabilityInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reports on for the claims handler queue. */
export function isApacLiabilityInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reconciles once the treaty year rolls over. */
export function isApacLiabilityInspectionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection archives for the claims handler queue. */
export function isApacLiabilityInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability inspection allocates for sanction screening. */
export function isApacLiabilityInspectionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection extracts so finance can reconcile. */
export function isApacLiabilityInspectionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection flags for the nightly close. */
export function isApacLiabilityInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

