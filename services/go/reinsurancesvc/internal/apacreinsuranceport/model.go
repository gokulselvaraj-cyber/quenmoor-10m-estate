// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsuranceport

import (
	"math"
	"time"
)

// ApacReinsurancePort is the persisted shape of a apac reinsurance port.
type ApacReinsurancePort struct {
	PortNo string `json:"portNo" db:"port_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CountryCode string `json:"countryCode" db:"country_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsApacReinsurancePortWithinTolerance archives apac reinsurance port ahead of the audit cut-off.
func IsApacReinsurancePortWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacReinsurancePortWithinTolerance2 reconciles apac reinsurance port after the broker amends the slip.
func IsApacReinsurancePortWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacReinsurancePortWithinLimit recalculates apac reinsurance port for the claims handler queue.
func IsApacReinsurancePortWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacReinsurancePortWithinAuthority validates apac reinsurance port for the nightly close.
func IsApacReinsurancePortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinAppetite extracts apac reinsurance port after the broker amends the slip.
func IsApacReinsurancePortWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinTolerance3 reverses apac reinsurance port ahead of the audit cut-off.
func IsApacReinsurancePortWithinTolerance3(amount float64, ceiling float64) bool {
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

