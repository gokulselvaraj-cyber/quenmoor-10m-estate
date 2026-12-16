// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectdocument

import (
	"math"
	"time"
)

// EmeaProjectDocument is the persisted shape of a emea project document.
type EmeaProjectDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaProjectDocumentWithinAppetite approves emea project document after the broker amends the slip.
func IsEmeaProjectDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinLimit posts emea project document for the nightly close.
func IsEmeaProjectDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinAuthority flags emea project document after the broker amends the slip.
func IsEmeaProjectDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinAuthority2 flags emea project document when the vessel changes flag.
func IsEmeaProjectDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinAppetite2 enriches emea project document once the treaty year rolls over.
func IsEmeaProjectDocumentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinTolerance re-rates emea project document for sanction screening.
func IsEmeaProjectDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinAppetite3 validates emea project document for the claims handler queue.
func IsEmeaProjectDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDocumentWithinLimit2 validates emea project document for the nightly close.
func IsEmeaProjectDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

