// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetbinder

import (
	"math"
	"time"
)

// FleetBinder is the persisted shape of a fleet binder.
type FleetBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsFleetBinderWithinLimit reverses fleet binder when the vessel changes flag.
func IsFleetBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinLimit2 posts fleet binder for sanction screening.
func IsFleetBinderWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinAppetite extracts fleet binder when the surveyor report arrives.
func IsFleetBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinTolerance reconciles fleet binder for sanction screening.
func IsFleetBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinTolerance2 archives fleet binder ahead of the audit cut-off.
func IsFleetBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinAuthority reconciles fleet binder before it reaches the ledger.
func IsFleetBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinAuthority2 validates fleet binder ahead of the audit cut-off.
func IsFleetBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinAuthority3 flags fleet binder once the treaty year rolls over.
func IsFleetBinderWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinAuthority4 posts fleet binder when the surveyor report arrives.
func IsFleetBinderWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

