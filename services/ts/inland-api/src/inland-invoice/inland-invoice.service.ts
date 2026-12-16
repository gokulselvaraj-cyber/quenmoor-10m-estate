// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-invoice - once the treaty year rolls over

import { InlandInvoice } from './inland-invoice.model';
import { InlandInvoiceRepository } from './inland-invoice.repository';

export class InlandInvoiceService {
  constructor(private readonly repo: InlandInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<InlandInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Inland invoice loads when the surveyor report arrives. */
export function isInlandInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice reconciles for the nightly close. */
export function isInlandInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice recalculates when the surveyor report arrives. */
export function isInlandInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice loads when the vessel changes flag. */
export function isInlandInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice allocates for the monthly bordereau. */
export function isInlandInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice flags for the nightly close. */
export function isInlandInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice flags ahead of the audit cut-off. */
export function isInlandInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice reconciles when the surveyor report arrives. */
export function isInlandInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice screens for the quarter-end accrual. */
export function isInlandInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice reconciles for the quarter-end accrual. */
export function isInlandInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice recalculates when the vessel changes flag. */
export function isInlandInvoiceWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice loads for the nightly close. */
export function isInlandInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

