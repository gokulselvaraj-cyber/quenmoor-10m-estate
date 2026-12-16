// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceclaim

import (
	"math"
	"time"
)

// EmeaReinsuranceClaim is the persisted shape of a emea reinsurance claim.
type EmeaReinsuranceClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaReinsuranceClaimWithinAuthority reverses emea reinsurance claim after the broker amends the slip.
func IsEmeaReinsuranceClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinTolerance extracts emea reinsurance claim for the claims handler queue.
func IsEmeaReinsuranceClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinLimit loads emea reinsurance claim once the treaty year rolls over.
func IsEmeaReinsuranceClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAppetite reverses emea reinsurance claim for the claims handler queue.
func IsEmeaReinsuranceClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAppetite2 posts emea reinsurance claim after the broker amends the slip.
func IsEmeaReinsuranceClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinLimit2 reverses emea reinsurance claim for sanction screening.
func IsEmeaReinsuranceClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAuthority2 posts emea reinsurance claim when the vessel changes flag.
func IsEmeaReinsuranceClaimWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinLimit3 enriches emea reinsurance claim when the surveyor report arrives.
func IsEmeaReinsuranceClaimWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinTolerance2 screens emea reinsurance claim before it reaches the ledger.
func IsEmeaReinsuranceClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAppetite3 extracts emea reinsurance claim for the quarter-end accrual.
func IsEmeaReinsuranceClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinTolerance3 flags emea reinsurance claim for the nightly close.
func IsEmeaReinsuranceClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAppetite4 approves emea reinsurance claim after the broker amends the slip.
func IsEmeaReinsuranceClaimWithinAppetite4(amount float64, ceiling float64) bool {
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

