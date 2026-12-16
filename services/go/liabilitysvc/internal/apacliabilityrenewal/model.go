// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityrenewal

import (
	"math"
)

// ApacLiabilityRenewal is the persisted shape of a apac liability renewal.
type ApacLiabilityRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsApacLiabilityRenewalWithinAuthority enriches apac liability renewal for sanction screening.
func IsApacLiabilityRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinLimit archives apac liability renewal for the monthly bordereau.
func IsApacLiabilityRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAuthority2 screens apac liability renewal so finance can reconcile.
func IsApacLiabilityRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAuthority3 reverses apac liability renewal for the nightly close.
func IsApacLiabilityRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAppetite recalculates apac liability renewal when the vessel changes flag.
func IsApacLiabilityRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinLimit2 loads apac liability renewal for the quarter-end accrual.
func IsApacLiabilityRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAppetite2 loads apac liability renewal for the quarter-end accrual.
func IsApacLiabilityRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAppetite3 re-rates apac liability renewal ahead of the audit cut-off.
func IsApacLiabilityRenewalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAuthority4 approves apac liability renewal for the nightly close.
func IsApacLiabilityRenewalWithinAuthority4(amount float64, ceiling float64) bool {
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

