// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-invoice - for sanction screening

import { FleetInvoice } from './fleet-invoice.model';
import { FleetInvoiceRepository } from './fleet-invoice.repository';

export class FleetInvoiceService {
  constructor(private readonly repo: FleetInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<FleetInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Fleet invoice recalculates for sanction screening. */
export function isFleetInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet invoice re-rates when the vessel changes flag. */
export function isFleetInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice flags when the surveyor report arrives. */
export function isFleetInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet invoice flags once the treaty year rolls over. */
export function isFleetInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice re-rates for the monthly bordereau. */
export function isFleetInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice reconciles when the vessel changes flag. */
export function isFleetInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

