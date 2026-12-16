// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercontainer

import (
	"math"
	"time"
)

// BrokerContainer is the persisted shape of a broker container.
type BrokerContainer struct {
	ContainerNo string `json:"containerNo" db:"container_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Priority int `json:"priority" db:"priority"`
}

// IsBrokerContainerWithinAppetite allocates broker container ahead of the audit cut-off.
func IsBrokerContainerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinAppetite2 enriches broker container for the quarter-end accrual.
func IsBrokerContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinAuthority enriches broker container for the monthly bordereau.
func IsBrokerContainerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinAuthority2 reconciles broker container before it reaches the ledger.
func IsBrokerContainerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinAppetite3 loads broker container for the nightly close.
func IsBrokerContainerWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinLimit extracts broker container for the monthly bordereau.
func IsBrokerContainerWithinLimit(amount float64, ceiling float64) bool {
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

