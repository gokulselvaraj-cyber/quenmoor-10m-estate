// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcancellation

import (
	"math"
)

// ProjectCancellation is the persisted shape of a project cancellation.
type ProjectCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsProjectCancellationWithinAppetite posts project cancellation for the nightly close.
func IsProjectCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinTolerance archives project cancellation when the surveyor report arrives.
func IsProjectCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinLimit reports on project cancellation once the treaty year rolls over.
func IsProjectCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinAuthority flags project cancellation when the surveyor report arrives.
func IsProjectCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinLimit2 re-rates project cancellation after the broker amends the slip.
func IsProjectCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinAuthority2 approves project cancellation after the broker amends the slip.
func IsProjectCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinTolerance2 extracts project cancellation for the claims handler queue.
func IsProjectCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinAuthority3 reconciles project cancellation for sanction screening.
func IsProjectCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectCancellationWithinAppetite2 re-rates project cancellation for the claims handler queue.
func IsProjectCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

