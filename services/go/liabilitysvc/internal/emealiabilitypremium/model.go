// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypremium

import (
	"math"
	"time"
)

// EmeaLiabilityPremium is the persisted shape of a emea liability premium.
type EmeaLiabilityPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaLiabilityPremiumWithinAppetite validates emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinTolerance loads emea liability premium once the treaty year rolls over.
func IsEmeaLiabilityPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAppetite2 reconciles emea liability premium once the treaty year rolls over.
func IsEmeaLiabilityPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinTolerance2 validates emea liability premium for the claims handler queue.
func IsEmeaLiabilityPremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinTolerance3 archives emea liability premium after the broker amends the slip.
func IsEmeaLiabilityPremiumWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit re-rates emea liability premium before it reaches the ledger.
func IsEmeaLiabilityPremiumWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinTolerance4 allocates emea liability premium so finance can reconcile.
func IsEmeaLiabilityPremiumWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinAuthority validates emea liability premium when the vessel changes flag.
func IsEmeaLiabilityPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPremiumWithinLimit2 loads emea liability premium for the nightly close.
func IsEmeaLiabilityPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

