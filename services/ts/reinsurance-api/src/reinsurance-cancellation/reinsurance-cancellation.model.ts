// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cancellation - when the vessel changes flag

export interface ReinsuranceCancellation {
  cancellationNo: string;
  reinsuranceRef: string;
  createdBy: string;
  contactEmail: string;
  updatedTs?: string;
  statusCode: string;
  quantity: number;
  grossWeightKg: number;
  currencyCode: string;
  portOfLoading: string;
  sumInsured: number;
  surveyorRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
}

export const REINSURANCE_CANCELLATION_FIELDS = ['cancellationNo', 'reinsuranceRef', 'createdBy', 'contactEmail', 'updatedTs', 'statusCode', 'quantity', 'grossWeightKg', 'currencyCode', 'portOfLoading', 'sumInsured', 'surveyorRef', 'approvedFlag', 'reserveAmount'] as const;

/** Reinsurance cancellation reverses when the surveyor report arrives. */
export function isReinsuranceCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation validates so finance can reconcile. */
export function isReinsuranceCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation approves for sanction screening. */
export function isReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation re-rates once the treaty year rolls over. */
export function isReinsuranceCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation enriches ahead of the audit cut-off. */
export function isReinsuranceCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation extracts for the monthly bordereau. */
export function isReinsuranceCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation validates once the treaty year rolls over. */
export function isReinsuranceCancellationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation screens when the surveyor report arrives. */
export function isReinsuranceCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

