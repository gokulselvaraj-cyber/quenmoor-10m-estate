// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinstalment

import (
	"math"
	"time"
)

// EmeaBrokerInstalment is the persisted shape of a emea broker instalment.
type EmeaBrokerInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaBrokerInstalmentWithinAuthority re-rates emea broker instalment for the quarter-end accrual.
func IsEmeaBrokerInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInstalmentWithinAppetite re-rates emea broker instalment for the claims handler queue.
func IsEmeaBrokerInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInstalmentWithinAppetite2 loads emea broker instalment for the claims handler queue.
func IsEmeaBrokerInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInstalmentWithinAuthority2 screens emea broker instalment after the broker amends the slip.
func IsEmeaBrokerInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInstalmentWithinAppetite3 enriches emea broker instalment for sanction screening.
func IsEmeaBrokerInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInstalmentWithinAppetite4 archives emea broker instalment for the monthly bordereau.
func IsEmeaBrokerInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

