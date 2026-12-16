// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-port - so finance can reconcile

import { ApacLiabilityPort } from './apac-liability-port.model';
import { ApacLiabilityPortRepository } from './apac-liability-port.repository';

export class ApacLiabilityPortService {
  constructor(private readonly repo: ApacLiabilityPortRepository) {}

  async lookup(portNo: string): Promise<ApacLiabilityPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac liability port reports on for sanction screening. */
export function isApacLiabilityPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability port screens after the broker amends the slip. */
export function isApacLiabilityPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port recalculates for the claims handler queue. */
export function isApacLiabilityPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability port posts ahead of the audit cut-off. */
export function isApacLiabilityPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability port extracts when the vessel changes flag. */
export function isApacLiabilityPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability port posts after the broker amends the slip. */
export function isApacLiabilityPortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability port re-rates so finance can reconcile. */
export function isApacLiabilityPortWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability port flags for the claims handler queue. */
export function isApacLiabilityPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability port archives when the surveyor report arrives. */
export function isApacLiabilityPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability port archives before it reaches the ledger. */
export function isApacLiabilityPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

