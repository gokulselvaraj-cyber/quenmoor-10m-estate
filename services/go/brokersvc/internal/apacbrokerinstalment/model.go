// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerinstalment

import (
	"math"
	"time"
)

// ApacBrokerInstalment is the persisted shape of a apac broker instalment.
type ApacBrokerInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Remarks string `json:"remarks" db:"remarks"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsApacBrokerInstalmentWithinAppetite flags apac broker instalment for the nightly close.
func IsApacBrokerInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacBrokerInstalmentWithinAuthority approves apac broker instalment once the treaty year rolls over.
func IsApacBrokerInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

