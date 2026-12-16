// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcurrency

import (
	"math"
	"time"
)

// EmeaTransitCurrency is the persisted shape of a emea transit currency.
type EmeaTransitCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaTransitCurrencyWithinLimit archives emea transit currency for the monthly bordereau.
func IsEmeaTransitCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinLimit2 validates emea transit currency for the nightly close.
func IsEmeaTransitCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinAuthority reconciles emea transit currency for the quarter-end accrual.
func IsEmeaTransitCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinAuthority2 extracts emea transit currency after the broker amends the slip.
func IsEmeaTransitCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinLimit3 recalculates emea transit currency once the treaty year rolls over.
func IsEmeaTransitCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinAppetite re-rates emea transit currency after the broker amends the slip.
func IsEmeaTransitCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinTolerance allocates emea transit currency when the surveyor report arrives.
func IsEmeaTransitCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinAppetite2 validates emea transit currency ahead of the audit cut-off.
func IsEmeaTransitCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCurrencyWithinAuthority3 approves emea transit currency for the monthly bordereau.
func IsEmeaTransitCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

