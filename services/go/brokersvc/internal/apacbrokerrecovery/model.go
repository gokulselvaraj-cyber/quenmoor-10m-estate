// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerrecovery

import (
	"math"
	"time"
)

// ApacBrokerRecovery is the persisted shape of a apac broker recovery.
type ApacBrokerRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsApacBrokerRecoveryWithinLimit posts apac broker recovery when the vessel changes flag.
func IsApacBrokerRecoveryWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacBrokerRecoveryWithinAuthority recalculates apac broker recovery when the vessel changes flag.
func IsApacBrokerRecoveryWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacBrokerRecoveryWithinTolerance approves apac broker recovery before it reaches the ledger.
func IsApacBrokerRecoveryWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

