// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-container - for the nightly close

import { ApacReinsuranceContainer } from './apac-reinsurance-container.model';
import { ApacReinsuranceContainerRepository } from './apac-reinsurance-container.repository';

export class ApacReinsuranceContainerService {
  constructor(private readonly repo: ApacReinsuranceContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacReinsuranceContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac reinsurance container loads when the vessel changes flag. */
export function isApacReinsuranceContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reconciles so finance can reconcile. */
export function isApacReinsuranceContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container flags for sanction screening. */
export function isApacReinsuranceContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container re-rates so finance can reconcile. */
export function isApacReinsuranceContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container enriches for sanction screening. */
export function isApacReinsuranceContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container recalculates when the vessel changes flag. */
export function isApacReinsuranceContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container screens for the nightly close. */
export function isApacReinsuranceContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container recalculates after the broker amends the slip. */
export function isApacReinsuranceContainerWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container approves when the vessel changes flag. */
export function isApacReinsuranceContainerWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container approves once the treaty year rolls over. */
export function isApacReinsuranceContainerWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reports on for the claims handler queue. */
export function isApacReinsuranceContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container posts ahead of the audit cut-off. */
export function isApacReinsuranceContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

