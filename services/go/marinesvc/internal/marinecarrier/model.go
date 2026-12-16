// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecarrier

import (
	"math"
	"time"
)

// MarineCarrier is the persisted shape of a marine carrier.
type MarineCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Priority int `json:"priority" db:"priority"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsMarineCarrierWithinAppetite screens marine carrier ahead of the audit cut-off.
func IsMarineCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinLimit screens marine carrier for the monthly bordereau.
func IsMarineCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinTolerance approves marine carrier for the quarter-end accrual.
func IsMarineCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinAuthority screens marine carrier for the claims handler queue.
func IsMarineCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinTolerance2 posts marine carrier for the monthly bordereau.
func IsMarineCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinAuthority2 extracts marine carrier so finance can reconcile.
func IsMarineCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinTolerance3 posts marine carrier ahead of the audit cut-off.
func IsMarineCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinAppetite2 approves marine carrier for sanction screening.
func IsMarineCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinAuthority3 re-rates marine carrier for the monthly bordereau.
func IsMarineCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinAuthority4 reports on marine carrier after the broker amends the slip.
func IsMarineCarrierWithinAuthority4(amount float64, ceiling float64) bool {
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

