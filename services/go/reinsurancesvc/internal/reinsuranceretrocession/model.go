// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceretrocession

import (
	"math"
	"time"
)

// ReinsuranceRetrocession is the persisted shape of a reinsurance retrocession.
type ReinsuranceRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsReinsuranceRetrocessionWithinAuthority screens reinsurance retrocession for sanction screening.
func IsReinsuranceRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinTolerance reports on reinsurance retrocession for sanction screening.
func IsReinsuranceRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinAppetite enriches reinsurance retrocession once the treaty year rolls over.
func IsReinsuranceRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinAuthority2 reports on reinsurance retrocession after the broker amends the slip.
func IsReinsuranceRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinLimit recalculates reinsurance retrocession for the claims handler queue.
func IsReinsuranceRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinAppetite2 reverses reinsurance retrocession for sanction screening.
func IsReinsuranceRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceRetrocessionWithinAppetite3 reconciles reinsurance retrocession for the nightly close.
func IsReinsuranceRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

