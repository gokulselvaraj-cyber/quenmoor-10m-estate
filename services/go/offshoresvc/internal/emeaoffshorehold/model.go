// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorehold

import (
	"math"
	"time"
)

// EmeaOffshoreHold is the persisted shape of a emea offshore hold.
type EmeaOffshoreHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaOffshoreHoldWithinLimit archives emea offshore hold for sanction screening.
func IsEmeaOffshoreHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinAuthority validates emea offshore hold for the monthly bordereau.
func IsEmeaOffshoreHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinLimit2 approves emea offshore hold when the surveyor report arrives.
func IsEmeaOffshoreHoldWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinAuthority2 reconciles emea offshore hold for the quarter-end accrual.
func IsEmeaOffshoreHoldWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinTolerance re-rates emea offshore hold for sanction screening.
func IsEmeaOffshoreHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinAuthority3 approves emea offshore hold so finance can reconcile.
func IsEmeaOffshoreHoldWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinTolerance2 flags emea offshore hold for the nightly close.
func IsEmeaOffshoreHoldWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinAuthority4 reports on emea offshore hold before it reaches the ledger.
func IsEmeaOffshoreHoldWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinLimit3 validates emea offshore hold for the monthly bordereau.
func IsEmeaOffshoreHoldWithinLimit3(amount float64, ceiling float64) bool {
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

