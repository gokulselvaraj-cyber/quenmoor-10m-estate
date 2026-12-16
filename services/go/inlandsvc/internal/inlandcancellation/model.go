// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcancellation

import (
	"math"
	"time"
)

// InlandCancellation is the persisted shape of a inland cancellation.
type InlandCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsInlandCancellationWithinAuthority extracts inland cancellation when the vessel changes flag.
func IsInlandCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAppetite reports on inland cancellation ahead of the audit cut-off.
func IsInlandCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAuthority2 reverses inland cancellation for the nightly close.
func IsInlandCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinLimit enriches inland cancellation when the vessel changes flag.
func IsInlandCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAppetite2 re-rates inland cancellation for sanction screening.
func IsInlandCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAuthority3 loads inland cancellation for sanction screening.
func IsInlandCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinLimit2 flags inland cancellation ahead of the audit cut-off.
func IsInlandCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAuthority4 validates inland cancellation before it reaches the ledger.
func IsInlandCancellationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAppetite3 loads inland cancellation for the quarter-end accrual.
func IsInlandCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

