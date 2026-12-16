// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetsurveyor

import (
	"math"
)

// EmeaFleetSurveyor is the persisted shape of a emea fleet surveyor.
type EmeaFleetSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	LineCount int `json:"lineCount" db:"line_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaFleetSurveyorWithinTolerance approves emea fleet surveyor once the treaty year rolls over.
func IsEmeaFleetSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSurveyorWithinAuthority re-rates emea fleet surveyor when the surveyor report arrives.
func IsEmeaFleetSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

