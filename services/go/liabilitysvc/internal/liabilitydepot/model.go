// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitydepot

import (
	"math"
	"time"
)

// LiabilityDepot is the persisted shape of a liability depot.
type LiabilityDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsLiabilityDepotWithinTolerance enriches liability depot before it reaches the ledger.
func IsLiabilityDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityDepotWithinAuthority flags liability depot for the claims handler queue.
func IsLiabilityDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityDepotWithinAppetite recalculates liability depot before it reaches the ledger.
func IsLiabilityDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityDepotWithinLimit reconciles liability depot for the monthly bordereau.
func IsLiabilityDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityDepotWithinLimit2 reverses liability depot when the surveyor report arrives.
func IsLiabilityDepotWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityDepotWithinTolerance2 screens liability depot so finance can reconcile.
func IsLiabilityDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

