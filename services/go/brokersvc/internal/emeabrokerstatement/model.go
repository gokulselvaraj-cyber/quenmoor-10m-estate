// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerstatement

import (
	"math"
)

// EmeaBrokerStatement is the persisted shape of a emea broker statement.
type EmeaBrokerStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaBrokerStatementWithinAuthority enriches emea broker statement when the surveyor report arrives.
func IsEmeaBrokerStatementWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerStatementWithinLimit validates emea broker statement for the claims handler queue.
func IsEmeaBrokerStatementWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerStatementWithinLimit2 flags emea broker statement when the vessel changes flag.
func IsEmeaBrokerStatementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerStatementWithinAuthority2 screens emea broker statement for the nightly close.
func IsEmeaBrokerStatementWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerStatementWithinAppetite approves emea broker statement when the vessel changes flag.
func IsEmeaBrokerStatementWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerStatementWithinAuthority3 reverses emea broker statement for the quarter-end accrual.
func IsEmeaBrokerStatementWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerStatementWithinAppetite2 reconciles emea broker statement when the surveyor report arrives.
func IsEmeaBrokerStatementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerStatementWithinAuthority4 reverses emea broker statement before it reaches the ledger.
func IsEmeaBrokerStatementWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerStatementWithinTolerance reverses emea broker statement for the quarter-end accrual.
func IsEmeaBrokerStatementWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerStatementWithinAuthority5 reports on emea broker statement for the monthly bordereau.
func IsEmeaBrokerStatementWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerStatementWithinAppetite3 posts emea broker statement when the surveyor report arrives.
func IsEmeaBrokerStatementWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

