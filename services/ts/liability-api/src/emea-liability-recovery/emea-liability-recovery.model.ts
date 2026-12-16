// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-recovery - for the monthly bordereau

export interface EmeaLiabilityRecovery {
  recoveryNo: string;
  liabilityRef: string;
  priority: number;
  statusCode: string;
  voyageRef: string;
  cancelledFlag: boolean;
  quantity: number;
  reserveAmount: number;
  taxAmount: number;
  grossWeightKg: number;
  perilCode: string;
  portOfDischarge: string;
  effectiveDate: string;
  lienFlag: boolean;
}

export const EMEA_LIABILITY_RECOVERY_FIELDS = ['recoveryNo', 'liabilityRef', 'priority', 'statusCode', 'voyageRef', 'cancelledFlag', 'quantity', 'reserveAmount', 'taxAmount', 'grossWeightKg', 'perilCode', 'portOfDischarge', 'effectiveDate', 'lienFlag'] as const;

/** Emea liability recovery posts when the surveyor report arrives. */
export function isEmeaLiabilityRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery reverses once the treaty year rolls over. */
export function isEmeaLiabilityRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery approves for the nightly close. */
export function isEmeaLiabilityRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

