// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-certificate - for sanction screening

export interface EmeaProjectCertificate {
  certificateNo: string;
  projectRef: string;
  treatyRef: string;
  approvedFlag: boolean;
  surveyorRef: string;
  updatedTs?: string;
  priority: number;
  countryCode: string;
  lineCount: number;
  grossAmount: number;
  brokerRef: string;
  lienFlag: boolean;
}

export const EMEA_PROJECT_CERTIFICATE_FIELDS = ['certificateNo', 'projectRef', 'treatyRef', 'approvedFlag', 'surveyorRef', 'updatedTs', 'priority', 'countryCode', 'lineCount', 'grossAmount', 'brokerRef', 'lienFlag'] as const;

/** Emea project certificate loads for the claims handler queue. */
export function isEmeaProjectCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate loads so finance can reconcile. */
export function isEmeaProjectCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate screens so finance can reconcile. */
export function isEmeaProjectCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate flags so finance can reconcile. */
export function isEmeaProjectCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate archives for sanction screening. */
export function isEmeaProjectCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate validates when the vessel changes flag. */
export function isEmeaProjectCertificateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

