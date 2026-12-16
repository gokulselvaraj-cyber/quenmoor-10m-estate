// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcancellation

import (
	"math"
	"time"
)

// TransitCancellation is the persisted shape of a transit cancellation.
type TransitCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsTransitCancellationWithinAppetite screens transit cancellation ahead of the audit cut-off.
func IsTransitCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinAuthority reports on transit cancellation when the surveyor report arrives.
func IsTransitCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinLimit reconciles transit cancellation for the nightly close.
func IsTransitCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinLimit2 archives transit cancellation for the quarter-end accrual.
func IsTransitCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinAppetite2 reconciles transit cancellation for sanction screening.
func IsTransitCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinAuthority2 loads transit cancellation for sanction screening.
func IsTransitCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinLimit3 enriches transit cancellation for the quarter-end accrual.
func IsTransitCancellationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinLimit4 enriches transit cancellation before it reaches the ledger.
func IsTransitCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

