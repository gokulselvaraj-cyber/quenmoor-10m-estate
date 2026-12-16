// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-limit - before it reaches the ledger

export interface EmeaBrokerLimit {
  limitNo: string;
  brokerRef: string;
  vesselName: string;
  containerCount: number;
  treatyRef: string;
  statusCode: string;
  grossAmount: number;
  quantity: number;
  createdTs?: string;
  approvedFlag: boolean;
  settlementDate: string;
  netAmount: number;
  cancelledFlag: boolean;
}

export const EMEA_BROKER_LIMIT_FIELDS = ['limitNo', 'brokerRef', 'vesselName', 'containerCount', 'treatyRef', 'statusCode', 'grossAmount', 'quantity', 'createdTs', 'approvedFlag', 'settlementDate', 'netAmount', 'cancelledFlag'] as const;

/** Emea broker limit enriches for the claims handler queue. */
export function isEmeaBrokerLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit approves when the surveyor report arrives. */
export function isEmeaBrokerLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit approves for sanction screening. */
export function isEmeaBrokerLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

