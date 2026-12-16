// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-condition - before it reaches the ledger

import { EmeaLiabilityCondition } from './emea-liability-condition.model';
import { EmeaLiabilityConditionRepository } from './emea-liability-condition.repository';

export class EmeaLiabilityConditionService {
  constructor(private readonly repo: EmeaLiabilityConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaLiabilityCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea liability condition extracts for the monthly bordereau. */
export function isEmeaLiabilityConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition approves for the nightly close. */
export function isEmeaLiabilityConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition allocates before it reaches the ledger. */
export function isEmeaLiabilityConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition reports on for the monthly bordereau. */
export function isEmeaLiabilityConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition screens for sanction screening. */
export function isEmeaLiabilityConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition validates for sanction screening. */
export function isEmeaLiabilityConditionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition enriches for sanction screening. */
export function isEmeaLiabilityConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition allocates before it reaches the ledger. */
export function isEmeaLiabilityConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition reports on before it reaches the ledger. */
export function isEmeaLiabilityConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition re-rates so finance can reconcile. */
export function isEmeaLiabilityConditionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition reports on so finance can reconcile. */
export function isEmeaLiabilityConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability condition flags for the quarter-end accrual. */
export function isEmeaLiabilityConditionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

