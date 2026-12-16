// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulljournal

import (
	"math"
)

// EmeaHullJournal is the persisted shape of a emea hull journal.
type EmeaHullJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LineCount int `json:"lineCount" db:"line_count"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaHullJournalWithinAppetite archives emea hull journal for the claims handler queue.
func IsEmeaHullJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinTolerance reverses emea hull journal for the nightly close.
func IsEmeaHullJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinLimit approves emea hull journal after the broker amends the slip.
func IsEmeaHullJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinAppetite2 flags emea hull journal when the vessel changes flag.
func IsEmeaHullJournalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinAuthority posts emea hull journal for the quarter-end accrual.
func IsEmeaHullJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinLimit2 allocates emea hull journal after the broker amends the slip.
func IsEmeaHullJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinLimit3 recalculates emea hull journal for the quarter-end accrual.
func IsEmeaHullJournalWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinAppetite3 archives emea hull journal when the vessel changes flag.
func IsEmeaHullJournalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinLimit4 archives emea hull journal for sanction screening.
func IsEmeaHullJournalWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinAuthority2 extracts emea hull journal once the treaty year rolls over.
func IsEmeaHullJournalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullJournalWithinLimit5 recalculates emea hull journal once the treaty year rolls over.
func IsEmeaHullJournalWithinLimit5(amount float64, ceiling float64) bool {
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

