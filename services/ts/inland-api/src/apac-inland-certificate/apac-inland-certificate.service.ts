// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-certificate - when the vessel changes flag

import { ApacInlandCertificate } from './apac-inland-certificate.model';
import { ApacInlandCertificateRepository } from './apac-inland-certificate.repository';

export class ApacInlandCertificateService {
  constructor(private readonly repo: ApacInlandCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacInlandCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac inland certificate loads when the surveyor report arrives. */
export function isApacInlandCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate approves for sanction screening. */
export function isApacInlandCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reverses ahead of the audit cut-off. */
export function isApacInlandCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate re-rates for the quarter-end accrual. */
export function isApacInlandCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland certificate re-rates before it reaches the ledger. */
export function isApacInlandCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland certificate extracts for the claims handler queue. */
export function isApacInlandCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate screens for the quarter-end accrual. */
export function isApacInlandCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate allocates once the treaty year rolls over. */
export function isApacInlandCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate loads after the broker amends the slip. */
export function isApacInlandCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate recalculates before it reaches the ledger. */
export function isApacInlandCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

