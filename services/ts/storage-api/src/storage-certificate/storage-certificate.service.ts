// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-certificate - for the monthly bordereau

import { StorageCertificate } from './storage-certificate.model';
import { StorageCertificateRepository } from './storage-certificate.repository';

export class StorageCertificateService {
  constructor(private readonly repo: StorageCertificateRepository) {}

  async lookup(certificateNo: string): Promise<StorageCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Storage certificate allocates before it reaches the ledger. */
export function isStorageCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate re-rates for the nightly close. */
export function isStorageCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage certificate allocates ahead of the audit cut-off. */
export function isStorageCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate enriches for the quarter-end accrual. */
export function isStorageCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate posts for sanction screening. */
export function isStorageCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate recalculates for the claims handler queue. */
export function isStorageCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage certificate re-rates ahead of the audit cut-off. */
export function isStorageCertificateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate validates ahead of the audit cut-off. */
export function isStorageCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage certificate reverses after the broker amends the slip. */
export function isStorageCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

