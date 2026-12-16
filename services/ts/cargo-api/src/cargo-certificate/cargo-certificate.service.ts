// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-certificate - ahead of the audit cut-off

import { CargoCertificate } from './cargo-certificate.model';
import { CargoCertificateRepository } from './cargo-certificate.repository';

export class CargoCertificateService {
  constructor(private readonly repo: CargoCertificateRepository) {}

  async lookup(certificateNo: string): Promise<CargoCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Cargo certificate screens when the surveyor report arrives. */
export function isCargoCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo certificate loads for the nightly close. */
export function isCargoCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate posts for the nightly close. */
export function isCargoCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo certificate reports on for the monthly bordereau. */
export function isCargoCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo certificate enriches so finance can reconcile. */
export function isCargoCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

