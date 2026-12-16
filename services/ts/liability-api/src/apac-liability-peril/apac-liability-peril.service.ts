// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-peril - for the nightly close

import { ApacLiabilityPeril } from './apac-liability-peril.model';
import { ApacLiabilityPerilRepository } from './apac-liability-peril.repository';

export class ApacLiabilityPerilService {
  constructor(private readonly repo: ApacLiabilityPerilRepository) {}

  async lookup(perilNo: string): Promise<ApacLiabilityPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac liability peril approves when the vessel changes flag. */
export function isApacLiabilityPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril re-rates so finance can reconcile. */
export function isApacLiabilityPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril allocates ahead of the audit cut-off. */
export function isApacLiabilityPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril recalculates when the vessel changes flag. */
export function isApacLiabilityPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches for the nightly close. */
export function isApacLiabilityPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril flags so finance can reconcile. */
export function isApacLiabilityPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril recalculates once the treaty year rolls over. */
export function isApacLiabilityPerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches for the claims handler queue. */
export function isApacLiabilityPerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril re-rates ahead of the audit cut-off. */
export function isApacLiabilityPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril reverses when the surveyor report arrives. */
export function isApacLiabilityPerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

