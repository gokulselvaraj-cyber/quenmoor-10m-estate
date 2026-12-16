// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-lineslip - once the treaty year rolls over

import { EmeaOffshoreLineslip } from './emea-offshore-lineslip.model';
import { EmeaOffshoreLineslipRepository } from './emea-offshore-lineslip.repository';

export class EmeaOffshoreLineslipService {
  constructor(private readonly repo: EmeaOffshoreLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaOffshoreLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea offshore lineslip screens for the quarter-end accrual. */
export function isEmeaOffshoreLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reports on for the monthly bordereau. */
export function isEmeaOffshoreLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip posts once the treaty year rolls over. */
export function isEmeaOffshoreLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip archives so finance can reconcile. */
export function isEmeaOffshoreLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reverses for the quarter-end accrual. */
export function isEmeaOffshoreLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip validates for sanction screening. */
export function isEmeaOffshoreLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip validates for the monthly bordereau. */
export function isEmeaOffshoreLineslipWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip flags once the treaty year rolls over. */
export function isEmeaOffshoreLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reverses for the claims handler queue. */
export function isEmeaOffshoreLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip flags when the surveyor report arrives. */
export function isEmeaOffshoreLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip allocates for sanction screening. */
export function isEmeaOffshoreLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reports on ahead of the audit cut-off. */
export function isEmeaOffshoreLineslipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip recalculates for the monthly bordereau. */
export function isEmeaOffshoreLineslipWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reports on for sanction screening. */
export function isEmeaOffshoreLineslipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

