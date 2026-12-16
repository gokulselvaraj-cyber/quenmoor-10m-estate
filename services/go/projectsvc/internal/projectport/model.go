// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectport

import (
	"math"
	"time"
)

// ProjectPort is the persisted shape of a project port.
type ProjectPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Quantity int `json:"quantity" db:"quantity"`
	Remarks string `json:"remarks" db:"remarks"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsProjectPortWithinAuthority archives project port for the nightly close.
func IsProjectPortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinAppetite re-rates project port for the quarter-end accrual.
func IsProjectPortWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinAppetite2 loads project port after the broker amends the slip.
func IsProjectPortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinLimit recalculates project port for the claims handler queue.
func IsProjectPortWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinAppetite3 validates project port for the quarter-end accrual.
func IsProjectPortWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinLimit2 approves project port before it reaches the ledger.
func IsProjectPortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinLimit3 reconciles project port for the quarter-end accrual.
func IsProjectPortWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectPortWithinLimit4 approves project port before it reaches the ledger.
func IsProjectPortWithinLimit4(amount float64, ceiling float64) bool {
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

