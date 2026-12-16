// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokeradjuster

import (
	"math"
	"time"
)

// EmeaBrokerAdjuster is the persisted shape of a emea broker adjuster.
type EmeaBrokerAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaBrokerAdjusterWithinLimit flags emea broker adjuster when the surveyor report arrives.
func IsEmeaBrokerAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinAppetite recalculates emea broker adjuster ahead of the audit cut-off.
func IsEmeaBrokerAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinAppetite2 extracts emea broker adjuster so finance can reconcile.
func IsEmeaBrokerAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit2 loads emea broker adjuster once the treaty year rolls over.
func IsEmeaBrokerAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinTolerance extracts emea broker adjuster after the broker amends the slip.
func IsEmeaBrokerAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

