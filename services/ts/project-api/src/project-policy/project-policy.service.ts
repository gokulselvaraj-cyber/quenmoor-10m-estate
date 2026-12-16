// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-policy - so finance can reconcile

import { ProjectPolicy } from './project-policy.model';
import { ProjectPolicyRepository } from './project-policy.repository';

export class ProjectPolicyService {
  constructor(private readonly repo: ProjectPolicyRepository) {}

  async lookup(policyNo: string): Promise<ProjectPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Project policy reports on after the broker amends the slip. */
export function isProjectPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy archives before it reaches the ledger. */
export function isProjectPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy validates when the vessel changes flag. */
export function isProjectPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy posts when the vessel changes flag. */
export function isProjectPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy validates for the claims handler queue. */
export function isProjectPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy enriches once the treaty year rolls over. */
export function isProjectPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

