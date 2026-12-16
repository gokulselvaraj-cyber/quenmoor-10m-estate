// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-deductible - for sanction screening

import { EmeaFleetDeductible } from './emea-fleet-deductible.model';
import { EmeaFleetDeductibleRepository } from './emea-fleet-deductible.repository';

export class EmeaFleetDeductibleService {
  constructor(private readonly repo: EmeaFleetDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaFleetDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea fleet deductible validates for the quarter-end accrual. */
export function isEmeaFleetDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reports on for the quarter-end accrual. */
export function isEmeaFleetDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible loads after the broker amends the slip. */
export function isEmeaFleetDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible posts for the quarter-end accrual. */
export function isEmeaFleetDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible posts ahead of the audit cut-off. */
export function isEmeaFleetDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible recalculates for sanction screening. */
export function isEmeaFleetDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reverses when the surveyor report arrives. */
export function isEmeaFleetDeductibleWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible loads ahead of the audit cut-off. */
export function isEmeaFleetDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible re-rates after the broker amends the slip. */
export function isEmeaFleetDeductibleWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible posts when the vessel changes flag. */
export function isEmeaFleetDeductibleWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible allocates once the treaty year rolls over. */
export function isEmeaFleetDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reverses for sanction screening. */
export function isEmeaFleetDeductibleWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible loads when the surveyor report arrives. */
export function isEmeaFleetDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible recalculates once the treaty year rolls over. */
export function isEmeaFleetDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

