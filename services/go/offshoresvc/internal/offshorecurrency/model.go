// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecurrency

import (
	"math"
	"time"
)

// OffshoreCurrency is the persisted shape of a offshore currency.
type OffshoreCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsOffshoreCurrencyWithinLimit enriches offshore currency after the broker amends the slip.
func IsOffshoreCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinAppetite posts offshore currency so finance can reconcile.
func IsOffshoreCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinAppetite2 allocates offshore currency when the vessel changes flag.
func IsOffshoreCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinLimit2 reports on offshore currency for the claims handler queue.
func IsOffshoreCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinAppetite3 re-rates offshore currency for the quarter-end accrual.
func IsOffshoreCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinTolerance posts offshore currency so finance can reconcile.
func IsOffshoreCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinAppetite4 re-rates offshore currency when the surveyor report arrives.
func IsOffshoreCurrencyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinAuthority reverses offshore currency for sanction screening.
func IsOffshoreCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinLimit3 recalculates offshore currency when the surveyor report arrives.
func IsOffshoreCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

