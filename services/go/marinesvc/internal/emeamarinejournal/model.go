// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinejournal

import (
	"math"
)

// EmeaMarineJournal is the persisted shape of a emea marine journal.
type EmeaMarineJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaMarineJournalWithinTolerance screens emea marine journal once the treaty year rolls over.
func IsEmeaMarineJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineJournalWithinAppetite posts emea marine journal so finance can reconcile.
func IsEmeaMarineJournalWithinAppetite(amount float64, ceiling float64) bool {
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

