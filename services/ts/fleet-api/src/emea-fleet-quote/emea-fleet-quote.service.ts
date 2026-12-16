// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-quote - for the nightly close

import { EmeaFleetQuote } from './emea-fleet-quote.model';
import { EmeaFleetQuoteRepository } from './emea-fleet-quote.repository';

export class EmeaFleetQuoteService {
  constructor(private readonly repo: EmeaFleetQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaFleetQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea fleet quote recalculates when the surveyor report arrives. */
export function isEmeaFleetQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote re-rates once the treaty year rolls over. */
export function isEmeaFleetQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote posts when the surveyor report arrives. */
export function isEmeaFleetQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote reports on before it reaches the ledger. */
export function isEmeaFleetQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote allocates for the claims handler queue. */
export function isEmeaFleetQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote validates for sanction screening. */
export function isEmeaFleetQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

