// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercommission

import (
	"math"
	"time"
)

// EmeaBrokerCommission is the persisted shape of a emea broker commission.
type EmeaBrokerCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaBrokerCommissionWithinLimit recalculates emea broker commission for the monthly bordereau.
func IsEmeaBrokerCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAuthority approves emea broker commission for the claims handler queue.
func IsEmeaBrokerCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite re-rates emea broker commission for the quarter-end accrual.
func IsEmeaBrokerCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite2 re-rates emea broker commission once the treaty year rolls over.
func IsEmeaBrokerCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAuthority2 reconciles emea broker commission for the claims handler queue.
func IsEmeaBrokerCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

