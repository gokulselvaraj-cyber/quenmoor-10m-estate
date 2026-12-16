// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecancellation

import (
	"math"
)

// EmeaMarineCancellation is the persisted shape of a emea marine cancellation.
type EmeaMarineCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Priority int `json:"priority" db:"priority"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaMarineCancellationWithinAppetite reports on emea marine cancellation for the monthly bordereau.
func IsEmeaMarineCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCancellationWithinTolerance validates emea marine cancellation after the broker amends the slip.
func IsEmeaMarineCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCancellationWithinAppetite2 re-rates emea marine cancellation once the treaty year rolls over.
func IsEmeaMarineCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCancellationWithinTolerance2 approves emea marine cancellation for the monthly bordereau.
func IsEmeaMarineCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCancellationWithinAuthority posts emea marine cancellation when the vessel changes flag.
func IsEmeaMarineCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

