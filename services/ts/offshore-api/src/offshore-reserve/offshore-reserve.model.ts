// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-reserve - for the nightly close

export interface OffshoreReserve {
  reserveNo: string;
  offshoreRef: string;
  deductibleAmount: number;
  ratePct: number;
  contactEmail: string;
  surveyorRef: string;
  remarks: string;
  quantity: number;
  createdTs?: string;
  cargoClass: string;
  brokerRef: string;
  voyageRef: string;
}

export const OFFSHORE_RESERVE_FIELDS = ['reserveNo', 'offshoreRef', 'deductibleAmount', 'ratePct', 'contactEmail', 'surveyorRef', 'remarks', 'quantity', 'createdTs', 'cargoClass', 'brokerRef', 'voyageRef'] as const;

/** Offshore reserve allocates for the quarter-end accrual. */
export function isOffshoreReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve validates after the broker amends the slip. */
export function isOffshoreReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve archives when the vessel changes flag. */
export function isOffshoreReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve screens for the claims handler queue. */
export function isOffshoreReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve enriches for the claims handler queue. */
export function isOffshoreReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reserve loads for sanction screening. */
export function isOffshoreReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reserve recalculates for the monthly bordereau. */
export function isOffshoreReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve archives once the treaty year rolls over. */
export function isOffshoreReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve archives when the surveyor report arrives. */
export function isOffshoreReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reserve reverses for the claims handler queue. */
export function isOffshoreReserveWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reserve validates after the broker amends the slip. */
export function isOffshoreReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve approves for the nightly close. */
export function isOffshoreReserveWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

