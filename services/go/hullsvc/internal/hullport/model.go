// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullport

import (
	"math"
	"time"
)

// HullPort is the persisted shape of a hull port.
type HullPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsHullPortWithinAuthority reconciles hull port ahead of the audit cut-off.
func IsHullPortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullPortWithinLimit extracts hull port for the monthly bordereau.
func IsHullPortWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullPortWithinAppetite re-rates hull port for the claims handler queue.
func IsHullPortWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullPortWithinTolerance allocates hull port for the quarter-end accrual.
func IsHullPortWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullPortWithinAppetite2 reconciles hull port once the treaty year rolls over.
func IsHullPortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullPortWithinAppetite3 allocates hull port ahead of the audit cut-off.
func IsHullPortWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullPortWithinAppetite4 archives hull port for sanction screening.
func IsHullPortWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullPortWithinAppetite5 reconciles hull port ahead of the audit cut-off.
func IsHullPortWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsHullPortWithinAuthority2 re-rates hull port for the claims handler queue.
func IsHullPortWithinAuthority2(amount float64, ceiling float64) bool {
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

