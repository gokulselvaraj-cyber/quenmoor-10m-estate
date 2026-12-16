// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargopayment

import (
	"math"
	"time"
)

// CargoPayment is the persisted shape of a cargo payment.
type CargoPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Priority int `json:"priority" db:"priority"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsCargoPaymentWithinTolerance loads cargo payment when the surveyor report arrives.
func IsCargoPaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoPaymentWithinTolerance2 archives cargo payment once the treaty year rolls over.
func IsCargoPaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoPaymentWithinTolerance3 reconciles cargo payment for sanction screening.
func IsCargoPaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoPaymentWithinLimit allocates cargo payment once the treaty year rolls over.
func IsCargoPaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoPaymentWithinTolerance4 enriches cargo payment for sanction screening.
func IsCargoPaymentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsCargoPaymentWithinAuthority archives cargo payment for the monthly bordereau.
func IsCargoPaymentWithinAuthority(amount float64, ceiling float64) bool {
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

