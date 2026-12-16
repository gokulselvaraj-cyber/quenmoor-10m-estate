// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-vessel - for the monthly bordereau

import { ApacHullVessel } from './apac-hull-vessel.model';
import { ApacHullVesselRepository } from './apac-hull-vessel.repository';

export class ApacHullVesselService {
  constructor(private readonly repo: ApacHullVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacHullVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac hull vessel enriches when the surveyor report arrives. */
export function isApacHullVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel reverses ahead of the audit cut-off. */
export function isApacHullVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel enriches for the monthly bordereau. */
export function isApacHullVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel reverses ahead of the audit cut-off. */
export function isApacHullVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull vessel recalculates for the quarter-end accrual. */
export function isApacHullVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel archives once the treaty year rolls over. */
export function isApacHullVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel recalculates before it reaches the ledger. */
export function isApacHullVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull vessel approves for the nightly close. */
export function isApacHullVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull vessel posts after the broker amends the slip. */
export function isApacHullVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

