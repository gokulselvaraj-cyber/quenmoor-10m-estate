// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-currency - for sanction screening

import { EmeaLiabilityCurrency } from './emea-liability-currency.model';
import { EmeaLiabilityCurrencyRepository } from './emea-liability-currency.repository';

export class EmeaLiabilityCurrencyService {
  constructor(private readonly repo: EmeaLiabilityCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaLiabilityCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea liability currency archives once the treaty year rolls over. */
export function isEmeaLiabilityCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency reports on when the vessel changes flag. */
export function isEmeaLiabilityCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency extracts when the surveyor report arrives. */
export function isEmeaLiabilityCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency allocates when the vessel changes flag. */
export function isEmeaLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency reconciles for the claims handler queue. */
export function isEmeaLiabilityCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency reverses for the nightly close. */
export function isEmeaLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency reports on before it reaches the ledger. */
export function isEmeaLiabilityCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency reconciles for sanction screening. */
export function isEmeaLiabilityCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency reverses once the treaty year rolls over. */
export function isEmeaLiabilityCurrencyWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency approves for the monthly bordereau. */
export function isEmeaLiabilityCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

