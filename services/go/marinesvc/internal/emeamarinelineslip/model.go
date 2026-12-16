// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinelineslip

import (
	"math"
	"time"
)

// EmeaMarineLineslip is the persisted shape of a emea marine lineslip.
type EmeaMarineLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaMarineLineslipWithinLimit screens emea marine lineslip once the treaty year rolls over.
func IsEmeaMarineLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinTolerance posts emea marine lineslip after the broker amends the slip.
func IsEmeaMarineLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinAppetite reverses emea marine lineslip ahead of the audit cut-off.
func IsEmeaMarineLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinAppetite2 flags emea marine lineslip before it reaches the ledger.
func IsEmeaMarineLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinAppetite3 screens emea marine lineslip once the treaty year rolls over.
func IsEmeaMarineLineslipWithinAppetite3(amount float64, ceiling float64) bool {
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

