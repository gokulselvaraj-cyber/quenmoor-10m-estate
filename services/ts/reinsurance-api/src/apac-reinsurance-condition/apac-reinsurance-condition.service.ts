// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-condition - for the nightly close

import { ApacReinsuranceCondition } from './apac-reinsurance-condition.model';
import { ApacReinsuranceConditionRepository } from './apac-reinsurance-condition.repository';

export class ApacReinsuranceConditionService {
  constructor(private readonly repo: ApacReinsuranceConditionRepository) {}

  async lookup(conditionNo: string): Promise<ApacReinsuranceCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Apac reinsurance condition approves for the nightly close. */
export function isApacReinsuranceConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reverses when the vessel changes flag. */
export function isApacReinsuranceConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition flags once the treaty year rolls over. */
export function isApacReinsuranceConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition enriches for sanction screening. */
export function isApacReinsuranceConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reverses for sanction screening. */
export function isApacReinsuranceConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition screens for sanction screening. */
export function isApacReinsuranceConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition extracts for the monthly bordereau. */
export function isApacReinsuranceConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition screens for the monthly bordereau. */
export function isApacReinsuranceConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition screens after the broker amends the slip. */
export function isApacReinsuranceConditionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition enriches for the nightly close. */
export function isApacReinsuranceConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reconciles for the nightly close. */
export function isApacReinsuranceConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition loads for the claims handler queue. */
export function isApacReinsuranceConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

