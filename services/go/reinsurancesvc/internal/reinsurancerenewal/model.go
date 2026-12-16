// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancerenewal

import (
	"math"
	"time"
)

// ReinsuranceRenewal is the persisted shape of a reinsurance renewal.
type ReinsuranceRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsReinsuranceRenewalWithinAppetite reconciles reinsurance renewal when the surveyor report arrives.
func IsReinsuranceRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinAuthority extracts reinsurance renewal before it reaches the ledger.
func IsReinsuranceRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinAppetite2 loads reinsurance renewal for sanction screening.
func IsReinsuranceRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinAuthority2 validates reinsurance renewal for the nightly close.
func IsReinsuranceRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinAppetite3 allocates reinsurance renewal for sanction screening.
func IsReinsuranceRenewalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinAppetite4 flags reinsurance renewal for the quarter-end accrual.
func IsReinsuranceRenewalWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsReinsuranceRenewalWithinAuthority3 flags reinsurance renewal so finance can reconcile.
func IsReinsuranceRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinLimit approves reinsurance renewal ahead of the audit cut-off.
func IsReinsuranceRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinAppetite5 reports on reinsurance renewal so finance can reconcile.
func IsReinsuranceRenewalWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceRenewalWithinTolerance re-rates reinsurance renewal for the claims handler queue.
func IsReinsuranceRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

