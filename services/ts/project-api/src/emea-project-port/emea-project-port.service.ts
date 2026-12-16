// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-port - once the treaty year rolls over

import { EmeaProjectPort } from './emea-project-port.model';
import { EmeaProjectPortRepository } from './emea-project-port.repository';

export class EmeaProjectPortService {
  constructor(private readonly repo: EmeaProjectPortRepository) {}

  async lookup(portNo: string): Promise<EmeaProjectPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea project port approves for the monthly bordereau. */
export function isEmeaProjectPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project port extracts after the broker amends the slip. */
export function isEmeaProjectPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port recalculates for the nightly close. */
export function isEmeaProjectPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port allocates ahead of the audit cut-off. */
export function isEmeaProjectPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project port allocates ahead of the audit cut-off. */
export function isEmeaProjectPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port screens so finance can reconcile. */
export function isEmeaProjectPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

