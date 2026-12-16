// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoport

import (
	"math"
	"time"
)

// CargoPort is the persisted shape of a cargo port.
type CargoPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsCargoPortWithinTolerance loads cargo port when the surveyor report arrives.
func IsCargoPortWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAppetite allocates cargo port before it reaches the ledger.
func IsCargoPortWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinLimit extracts cargo port for the quarter-end accrual.
func IsCargoPortWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAuthority flags cargo port when the surveyor report arrives.
func IsCargoPortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAuthority2 re-rates cargo port for the nightly close.
func IsCargoPortWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinLimit2 flags cargo port so finance can reconcile.
func IsCargoPortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAuthority3 extracts cargo port before it reaches the ledger.
func IsCargoPortWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAppetite2 recalculates cargo port once the treaty year rolls over.
func IsCargoPortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAppetite3 posts cargo port ahead of the audit cut-off.
func IsCargoPortWithinAppetite3(amount float64, ceiling float64) bool {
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

