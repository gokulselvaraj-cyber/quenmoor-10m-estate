// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-lineslip - for the claims handler queue

import { ApacMarineLineslip } from './apac-marine-lineslip.model';
import { ApacMarineLineslipRepository } from './apac-marine-lineslip.repository';

export class ApacMarineLineslipService {
  constructor(private readonly repo: ApacMarineLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacMarineLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac marine lineslip reports on when the surveyor report arrives. */
export function isApacMarineLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip recalculates for the monthly bordereau. */
export function isApacMarineLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip validates ahead of the audit cut-off. */
export function isApacMarineLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip extracts for sanction screening. */
export function isApacMarineLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip reconciles for the nightly close. */
export function isApacMarineLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip enriches for the claims handler queue. */
export function isApacMarineLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip enriches for the monthly bordereau. */
export function isApacMarineLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip re-rates so finance can reconcile. */
export function isApacMarineLineslipWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip reconciles once the treaty year rolls over. */
export function isApacMarineLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip validates after the broker amends the slip. */
export function isApacMarineLineslipWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip posts for sanction screening. */
export function isApacMarineLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip flags for the nightly close. */
export function isApacMarineLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

