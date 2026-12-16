// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercarrier

import (
	"math"
	"time"
)

// EmeaBrokerCarrier is the persisted shape of a emea broker carrier.
type EmeaBrokerCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsEmeaBrokerCarrierWithinAppetite flags emea broker carrier for the monthly bordereau.
func IsEmeaBrokerCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinTolerance posts emea broker carrier before it reaches the ledger.
func IsEmeaBrokerCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinTolerance2 loads emea broker carrier so finance can reconcile.
func IsEmeaBrokerCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinLimit reverses emea broker carrier once the treaty year rolls over.
func IsEmeaBrokerCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinAuthority screens emea broker carrier when the surveyor report arrives.
func IsEmeaBrokerCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinTolerance3 flags emea broker carrier ahead of the audit cut-off.
func IsEmeaBrokerCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinTolerance4 enriches emea broker carrier before it reaches the ledger.
func IsEmeaBrokerCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinAuthority2 reconciles emea broker carrier for the monthly bordereau.
func IsEmeaBrokerCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinAuthority3 reports on emea broker carrier for the monthly bordereau.
func IsEmeaBrokerCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCarrierWithinAppetite2 screens emea broker carrier once the treaty year rolls over.
func IsEmeaBrokerCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

