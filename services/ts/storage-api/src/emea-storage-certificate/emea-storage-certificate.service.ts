// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-certificate - ahead of the audit cut-off

import { EmeaStorageCertificate } from './emea-storage-certificate.model';
import { EmeaStorageCertificateRepository } from './emea-storage-certificate.repository';

export class EmeaStorageCertificateService {
  constructor(private readonly repo: EmeaStorageCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaStorageCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea storage certificate screens ahead of the audit cut-off. */
export function isEmeaStorageCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage certificate posts ahead of the audit cut-off. */
export function isEmeaStorageCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reconciles when the vessel changes flag. */
export function isEmeaStorageCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reverses once the treaty year rolls over. */
export function isEmeaStorageCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reports on when the vessel changes flag. */
export function isEmeaStorageCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reports on so finance can reconcile. */
export function isEmeaStorageCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reports on when the surveyor report arrives. */
export function isEmeaStorageCertificateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate screens for the quarter-end accrual. */
export function isEmeaStorageCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage certificate flags when the vessel changes flag. */
export function isEmeaStorageCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate loads when the surveyor report arrives. */
export function isEmeaStorageCertificateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reports on before it reaches the ledger. */
export function isEmeaStorageCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate approves for the nightly close. */
export function isEmeaStorageCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

