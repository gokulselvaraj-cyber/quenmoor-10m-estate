// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorerenewal

import (
	"math"
	"time"
)

// OffshoreRenewal is the persisted shape of a offshore renewal.
type OffshoreRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsOffshoreRenewalWithinLimit recalculates offshore renewal for the claims handler queue.
func IsOffshoreRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreRenewalWithinTolerance allocates offshore renewal once the treaty year rolls over.
func IsOffshoreRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreRenewalWithinLimit2 flags offshore renewal ahead of the audit cut-off.
func IsOffshoreRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreRenewalWithinAuthority allocates offshore renewal when the surveyor report arrives.
func IsOffshoreRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreRenewalWithinAppetite flags offshore renewal ahead of the audit cut-off.
func IsOffshoreRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreRenewalWithinAuthority2 flags offshore renewal before it reaches the ledger.
func IsOffshoreRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

