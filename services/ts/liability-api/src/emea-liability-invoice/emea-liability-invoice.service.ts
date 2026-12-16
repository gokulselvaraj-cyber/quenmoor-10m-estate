// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-invoice - once the treaty year rolls over

import { EmeaLiabilityInvoice } from './emea-liability-invoice.model';
import { EmeaLiabilityInvoiceRepository } from './emea-liability-invoice.repository';

export class EmeaLiabilityInvoiceService {
  constructor(private readonly repo: EmeaLiabilityInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaLiabilityInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea liability invoice archives for the nightly close. */
export function isEmeaLiabilityInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability invoice re-rates once the treaty year rolls over. */
export function isEmeaLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice re-rates for the quarter-end accrual. */
export function isEmeaLiabilityInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice enriches for sanction screening. */
export function isEmeaLiabilityInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability invoice loads when the vessel changes flag. */
export function isEmeaLiabilityInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability invoice recalculates for the claims handler queue. */
export function isEmeaLiabilityInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

