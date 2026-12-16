// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorejournal

import (
	"math"
	"time"
)

// EmeaOffshoreJournal is the persisted shape of a emea offshore journal.
type EmeaOffshoreJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaOffshoreJournalWithinLimit extracts emea offshore journal for the claims handler queue.
func IsEmeaOffshoreJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreJournalWithinAppetite enriches emea offshore journal so finance can reconcile.
func IsEmeaOffshoreJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreJournalWithinLimit2 validates emea offshore journal for the monthly bordereau.
func IsEmeaOffshoreJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreJournalWithinLimit3 loads emea offshore journal before it reaches the ledger.
func IsEmeaOffshoreJournalWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreJournalWithinAppetite2 flags emea offshore journal ahead of the audit cut-off.
func IsEmeaOffshoreJournalWithinAppetite2(amount float64, ceiling float64) bool {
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

