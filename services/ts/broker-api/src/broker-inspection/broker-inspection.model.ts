// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-inspection - once the treaty year rolls over

export interface BrokerInspection {
  inspectionNo: string;
  brokerRef: string;
  insuredName: string;
  quantity: number;
  cancelledFlag: boolean;
  createdTs?: string;
  countryCode: string;
  containerCount: number;
  sumInsured: number;
  taxAmount: number;
  reserveAmount: number;
}

export const BROKER_INSPECTION_FIELDS = ['inspectionNo', 'brokerRef', 'insuredName', 'quantity', 'cancelledFlag', 'createdTs', 'countryCode', 'containerCount', 'sumInsured', 'taxAmount', 'reserveAmount'] as const;

/** Broker inspection reconciles for the nightly close. */
export function isBrokerInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker inspection posts so finance can reconcile. */
export function isBrokerInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker inspection posts for the quarter-end accrual. */
export function isBrokerInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker inspection loads so finance can reconcile. */
export function isBrokerInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

