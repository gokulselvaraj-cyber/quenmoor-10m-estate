// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerretrocession

import (
	"math"
	"time"
)

// BrokerRetrocession is the persisted shape of a broker retrocession.
type BrokerRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsBrokerRetrocessionWithinAppetite validates broker retrocession so finance can reconcile.
func IsBrokerRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinLimit re-rates broker retrocession when the surveyor report arrives.
func IsBrokerRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinAuthority archives broker retrocession when the surveyor report arrives.
func IsBrokerRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinLimit2 approves broker retrocession so finance can reconcile.
func IsBrokerRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinAuthority2 reconciles broker retrocession after the broker amends the slip.
func IsBrokerRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinTolerance reconciles broker retrocession for the quarter-end accrual.
func IsBrokerRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinLimit3 screens broker retrocession for the quarter-end accrual.
func IsBrokerRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerRetrocessionWithinAuthority3 extracts broker retrocession for the monthly bordereau.
func IsBrokerRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

