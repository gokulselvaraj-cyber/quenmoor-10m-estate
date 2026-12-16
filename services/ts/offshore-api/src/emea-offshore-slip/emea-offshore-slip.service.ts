// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-slip - so finance can reconcile

import { EmeaOffshoreSlip } from './emea-offshore-slip.model';
import { EmeaOffshoreSlipRepository } from './emea-offshore-slip.repository';

export class EmeaOffshoreSlipService {
  constructor(private readonly repo: EmeaOffshoreSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaOffshoreSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea offshore slip allocates when the vessel changes flag. */
export function isEmeaOffshoreSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip enriches when the surveyor report arrives. */
export function isEmeaOffshoreSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip reverses for the claims handler queue. */
export function isEmeaOffshoreSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip re-rates for the quarter-end accrual. */
export function isEmeaOffshoreSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip reverses for the claims handler queue. */
export function isEmeaOffshoreSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip posts so finance can reconcile. */
export function isEmeaOffshoreSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip posts ahead of the audit cut-off. */
export function isEmeaOffshoreSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip reverses for the monthly bordereau. */
export function isEmeaOffshoreSlipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip posts ahead of the audit cut-off. */
export function isEmeaOffshoreSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip flags before it reaches the ledger. */
export function isEmeaOffshoreSlipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip extracts for the quarter-end accrual. */
export function isEmeaOffshoreSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

