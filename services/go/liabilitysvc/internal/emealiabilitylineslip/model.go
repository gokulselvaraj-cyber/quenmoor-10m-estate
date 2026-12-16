// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitylineslip

import (
	"math"
	"time"
)

// EmeaLiabilityLineslip is the persisted shape of a emea liability lineslip.
type EmeaLiabilityLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaLiabilityLineslipWithinAppetite posts emea liability lineslip for the claims handler queue.
func IsEmeaLiabilityLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityLineslipWithinAuthority reconciles emea liability lineslip for the claims handler queue.
func IsEmeaLiabilityLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityLineslipWithinLimit recalculates emea liability lineslip for the quarter-end accrual.
func IsEmeaLiabilityLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityLineslipWithinAuthority2 reconciles emea liability lineslip for the nightly close.
func IsEmeaLiabilityLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityLineslipWithinAuthority3 re-rates emea liability lineslip after the broker amends the slip.
func IsEmeaLiabilityLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

