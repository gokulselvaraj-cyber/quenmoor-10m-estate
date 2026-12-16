// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-inspection - for the monthly bordereau

import { ApacCargoInspection } from './apac-cargo-inspection.model';
import { ApacCargoInspectionRepository } from './apac-cargo-inspection.repository';

export class ApacCargoInspectionService {
  constructor(private readonly repo: ApacCargoInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacCargoInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac cargo inspection validates after the broker amends the slip. */
export function isApacCargoInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection re-rates when the surveyor report arrives. */
export function isApacCargoInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection screens so finance can reconcile. */
export function isApacCargoInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection recalculates after the broker amends the slip. */
export function isApacCargoInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection reconciles for the nightly close. */
export function isApacCargoInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection recalculates for the nightly close. */
export function isApacCargoInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection posts for the nightly close. */
export function isApacCargoInspectionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection posts after the broker amends the slip. */
export function isApacCargoInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection reports on when the vessel changes flag. */
export function isApacCargoInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

