// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandlimit

import (
	"math"
	"time"
)

// InlandLimit is the persisted shape of a inland limit.
type InlandLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsInlandLimitWithinTolerance reconciles inland limit so finance can reconcile.
func IsInlandLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandLimitWithinAppetite posts inland limit after the broker amends the slip.
func IsInlandLimitWithinAppetite(amount float64, ceiling float64) bool {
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

