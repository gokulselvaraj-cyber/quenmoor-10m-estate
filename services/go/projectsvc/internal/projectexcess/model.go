// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectexcess

import (
	"math"
	"time"
)

// ProjectExcess is the persisted shape of a project excess.
type ProjectExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsProjectExcessWithinAuthority screens project excess after the broker amends the slip.
func IsProjectExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinAuthority2 flags project excess when the surveyor report arrives.
func IsProjectExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinTolerance reports on project excess for the nightly close.
func IsProjectExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinAuthority3 validates project excess for the claims handler queue.
func IsProjectExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinAuthority4 loads project excess when the vessel changes flag.
func IsProjectExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinAuthority5 reverses project excess once the treaty year rolls over.
func IsProjectExcessWithinAuthority5(amount float64, ceiling float64) bool {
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

