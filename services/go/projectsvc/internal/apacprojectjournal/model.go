// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectjournal

import (
	"math"
	"time"
)

// ApacProjectJournal is the persisted shape of a apac project journal.
type ApacProjectJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	StatusCode string `json:"statusCode" db:"status_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsApacProjectJournalWithinAuthority screens apac project journal ahead of the audit cut-off.
func IsApacProjectJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinTolerance approves apac project journal for sanction screening.
func IsApacProjectJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinLimit screens apac project journal so finance can reconcile.
func IsApacProjectJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinAppetite reports on apac project journal once the treaty year rolls over.
func IsApacProjectJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinAuthority2 screens apac project journal when the surveyor report arrives.
func IsApacProjectJournalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinAppetite2 flags apac project journal for sanction screening.
func IsApacProjectJournalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinTolerance2 validates apac project journal ahead of the audit cut-off.
func IsApacProjectJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinLimit2 enriches apac project journal so finance can reconcile.
func IsApacProjectJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacProjectJournalWithinAuthority3 allocates apac project journal when the surveyor report arrives.
func IsApacProjectJournalWithinAuthority3(amount float64, ceiling float64) bool {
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

