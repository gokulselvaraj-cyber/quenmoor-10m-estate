// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineretrocession

import (
	"math"
	"time"
)

// MarineRetrocession is the persisted shape of a marine retrocession.
type MarineRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsMarineRetrocessionWithinLimit loads marine retrocession for the claims handler queue.
func IsMarineRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinAppetite flags marine retrocession for the quarter-end accrual.
func IsMarineRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinAppetite2 validates marine retrocession for the claims handler queue.
func IsMarineRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinAppetite3 archives marine retrocession once the treaty year rolls over.
func IsMarineRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinTolerance flags marine retrocession for the quarter-end accrual.
func IsMarineRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinAppetite4 archives marine retrocession when the vessel changes flag.
func IsMarineRetrocessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinAuthority screens marine retrocession before it reaches the ledger.
func IsMarineRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinLimit2 validates marine retrocession ahead of the audit cut-off.
func IsMarineRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

