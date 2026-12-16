// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-certificate - when the surveyor report arrives

import { ApacStorageCertificate } from './apac-storage-certificate.model';
import { ApacStorageCertificateRepository } from './apac-storage-certificate.repository';

export class ApacStorageCertificateService {
  constructor(private readonly repo: ApacStorageCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacStorageCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac storage certificate reports on before it reaches the ledger. */
export function isApacStorageCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate loads after the broker amends the slip. */
export function isApacStorageCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate flags ahead of the audit cut-off. */
export function isApacStorageCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate extracts when the vessel changes flag. */
export function isApacStorageCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate posts ahead of the audit cut-off. */
export function isApacStorageCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate archives before it reaches the ledger. */
export function isApacStorageCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate extracts when the vessel changes flag. */
export function isApacStorageCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate flags before it reaches the ledger. */
export function isApacStorageCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate posts for the claims handler queue. */
export function isApacStorageCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate recalculates once the treaty year rolls over. */
export function isApacStorageCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate flags when the surveyor report arrives. */
export function isApacStorageCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate approves after the broker amends the slip. */
export function isApacStorageCertificateWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate validates for the nightly close. */
export function isApacStorageCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate posts for the monthly bordereau. */
export function isApacStorageCertificateWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate loads once the treaty year rolls over. */
export function isApacStorageCertificateWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate reverses for the nightly close. */
export function isApacStorageCertificateWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

