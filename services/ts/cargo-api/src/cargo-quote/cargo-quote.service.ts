// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-quote - for the claims handler queue

import { CargoQuote } from './cargo-quote.model';
import { CargoQuoteRepository } from './cargo-quote.repository';

export class CargoQuoteService {
  constructor(private readonly repo: CargoQuoteRepository) {}

  async lookup(quoteNo: string): Promise<CargoQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Cargo quote archives for the monthly bordereau. */
export function isCargoQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo quote reverses after the broker amends the slip. */
export function isCargoQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote reports on when the surveyor report arrives. */
export function isCargoQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo quote reconciles for sanction screening. */
export function isCargoQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

