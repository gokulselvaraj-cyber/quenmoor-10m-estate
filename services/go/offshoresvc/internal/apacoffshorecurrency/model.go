// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorecurrency

import (
	"math"
	"time"
)

// ApacOffshoreCurrency is the persisted shape of a apac offshore currency.
type ApacOffshoreCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Remarks string `json:"remarks" db:"remarks"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsApacOffshoreCurrencyWithinAppetite validates apac offshore currency for sanction screening.
func IsApacOffshoreCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinTolerance approves apac offshore currency for sanction screening.
func IsApacOffshoreCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite2 screens apac offshore currency for the quarter-end accrual.
func IsApacOffshoreCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite3 recalculates apac offshore currency for sanction screening.
func IsApacOffshoreCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite4 screens apac offshore currency for the quarter-end accrual.
func IsApacOffshoreCurrencyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite5 enriches apac offshore currency ahead of the audit cut-off.
func IsApacOffshoreCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

