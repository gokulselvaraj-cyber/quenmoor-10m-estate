// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-certificate - when the vessel changes flag

import { ApacReinsuranceCertificate } from './apac-reinsurance-certificate.model';
import { ApacReinsuranceCertificateRepository } from './apac-reinsurance-certificate.repository';

export class ApacReinsuranceCertificateService {
  constructor(private readonly repo: ApacReinsuranceCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacReinsuranceCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac reinsurance certificate loads once the treaty year rolls over. */
export function isApacReinsuranceCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate archives when the vessel changes flag. */
export function isApacReinsuranceCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate allocates before it reaches the ledger. */
export function isApacReinsuranceCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate validates for the claims handler queue. */
export function isApacReinsuranceCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate recalculates for the quarter-end accrual. */
export function isApacReinsuranceCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate posts when the surveyor report arrives. */
export function isApacReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate validates ahead of the audit cut-off. */
export function isApacReinsuranceCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate flags for the claims handler queue. */
export function isApacReinsuranceCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reconciles for sanction screening. */
export function isApacReinsuranceCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate loads ahead of the audit cut-off. */
export function isApacReinsuranceCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate flags for sanction screening. */
export function isApacReinsuranceCertificateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate re-rates for the quarter-end accrual. */
export function isApacReinsuranceCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate archives for the monthly bordereau. */
export function isApacReinsuranceCertificateWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate approves for the monthly bordereau. */
export function isApacReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

