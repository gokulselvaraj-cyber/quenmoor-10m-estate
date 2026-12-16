// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-invoice - once the treaty year rolls over

import { EmeaOffshoreInvoice } from './emea-offshore-invoice.model';
import { EmeaOffshoreInvoiceRepository } from './emea-offshore-invoice.repository';

export class EmeaOffshoreInvoiceService {
  constructor(private readonly repo: EmeaOffshoreInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaOffshoreInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea offshore invoice reports on for the claims handler queue. */
export function isEmeaOffshoreInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reverses for the quarter-end accrual. */
export function isEmeaOffshoreInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice extracts when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice flags so finance can reconcile. */
export function isEmeaOffshoreInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice re-rates when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates for sanction screening. */
export function isEmeaOffshoreInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice screens so finance can reconcile. */
export function isEmeaOffshoreInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice loads ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice flags when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice enriches for the nightly close. */
export function isEmeaOffshoreInvoiceWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice loads once the treaty year rolls over. */
export function isEmeaOffshoreInvoiceWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reconciles when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice enriches when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

