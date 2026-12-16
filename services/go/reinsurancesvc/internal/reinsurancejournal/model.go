// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancejournal

import (
	"math"
	"time"
)

// ReinsuranceJournal is the persisted shape of a reinsurance journal.
type ReinsuranceJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsReinsuranceJournalWithinLimit posts reinsurance journal for the claims handler queue.
func IsReinsuranceJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceJournalWithinLimit2 reverses reinsurance journal ahead of the audit cut-off.
func IsReinsuranceJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceJournalWithinTolerance flags reinsurance journal before it reaches the ledger.
func IsReinsuranceJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceJournalWithinTolerance2 flags reinsurance journal for the nightly close.
func IsReinsuranceJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

