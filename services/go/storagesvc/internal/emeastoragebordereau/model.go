// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragebordereau

import (
	"math"
	"time"
)

// EmeaStorageBordereau is the persisted shape of a emea storage bordereau.
type EmeaStorageBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaStorageBordereauWithinAuthority reverses emea storage bordereau so finance can reconcile.
func IsEmeaStorageBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAppetite reconciles emea storage bordereau for the quarter-end accrual.
func IsEmeaStorageBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinTolerance reports on emea storage bordereau when the vessel changes flag.
func IsEmeaStorageBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinTolerance2 loads emea storage bordereau when the vessel changes flag.
func IsEmeaStorageBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAuthority2 allocates emea storage bordereau when the vessel changes flag.
func IsEmeaStorageBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAuthority3 loads emea storage bordereau for sanction screening.
func IsEmeaStorageBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAppetite2 extracts emea storage bordereau for the nightly close.
func IsEmeaStorageBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAppetite3 enriches emea storage bordereau when the surveyor report arrives.
func IsEmeaStorageBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAppetite4 extracts emea storage bordereau after the broker amends the slip.
func IsEmeaStorageBordereauWithinAppetite4(amount float64, ceiling float64) bool {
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

