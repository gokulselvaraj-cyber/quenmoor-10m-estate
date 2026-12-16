// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandtariff

import (
	"math"
	"time"
)

// EmeaInlandTariff is the persisted shape of a emea inland tariff.
type EmeaInlandTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsEmeaInlandTariffWithinLimit extracts emea inland tariff when the surveyor report arrives.
func IsEmeaInlandTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinAuthority posts emea inland tariff for the nightly close.
func IsEmeaInlandTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinTolerance approves emea inland tariff ahead of the audit cut-off.
func IsEmeaInlandTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinLimit2 screens emea inland tariff for the quarter-end accrual.
func IsEmeaInlandTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinAuthority2 posts emea inland tariff ahead of the audit cut-off.
func IsEmeaInlandTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinLimit3 flags emea inland tariff when the surveyor report arrives.
func IsEmeaInlandTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinAuthority3 reports on emea inland tariff once the treaty year rolls over.
func IsEmeaInlandTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinAuthority4 re-rates emea inland tariff for the nightly close.
func IsEmeaInlandTariffWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandTariffWithinTolerance2 posts emea inland tariff before it reaches the ledger.
func IsEmeaInlandTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

