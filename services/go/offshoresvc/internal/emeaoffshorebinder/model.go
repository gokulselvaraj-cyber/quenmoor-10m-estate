// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorebinder

import (
	"math"
	"time"
)

// EmeaOffshoreBinder is the persisted shape of a emea offshore binder.
type EmeaOffshoreBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsEmeaOffshoreBinderWithinAuthority screens emea offshore binder for the nightly close.
func IsEmeaOffshoreBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinTolerance extracts emea offshore binder for sanction screening.
func IsEmeaOffshoreBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinAppetite screens emea offshore binder so finance can reconcile.
func IsEmeaOffshoreBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinTolerance2 archives emea offshore binder so finance can reconcile.
func IsEmeaOffshoreBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinAuthority2 enriches emea offshore binder for the claims handler queue.
func IsEmeaOffshoreBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinAuthority3 reports on emea offshore binder when the vessel changes flag.
func IsEmeaOffshoreBinderWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinTolerance3 posts emea offshore binder once the treaty year rolls over.
func IsEmeaOffshoreBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinAuthority4 reverses emea offshore binder so finance can reconcile.
func IsEmeaOffshoreBinderWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinTolerance4 enriches emea offshore binder when the vessel changes flag.
func IsEmeaOffshoreBinderWithinTolerance4(amount float64, ceiling float64) bool {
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

