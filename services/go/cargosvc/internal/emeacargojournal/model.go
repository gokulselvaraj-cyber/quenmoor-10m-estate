// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargojournal

import (
	"math"
	"time"
)

// EmeaCargoJournal is the persisted shape of a emea cargo journal.
type EmeaCargoJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Priority int `json:"priority" db:"priority"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Remarks string `json:"remarks" db:"remarks"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaCargoJournalWithinAuthority loads emea cargo journal so finance can reconcile.
func IsEmeaCargoJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinLimit recalculates emea cargo journal after the broker amends the slip.
func IsEmeaCargoJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinAppetite allocates emea cargo journal when the surveyor report arrives.
func IsEmeaCargoJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinLimit2 re-rates emea cargo journal so finance can reconcile.
func IsEmeaCargoJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinLimit3 reports on emea cargo journal before it reaches the ledger.
func IsEmeaCargoJournalWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinLimit4 screens emea cargo journal when the surveyor report arrives.
func IsEmeaCargoJournalWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinLimit5 re-rates emea cargo journal for the quarter-end accrual.
func IsEmeaCargoJournalWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinLimit6 posts emea cargo journal for the quarter-end accrual.
func IsEmeaCargoJournalWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoJournalWithinTolerance archives emea cargo journal before it reaches the ledger.
func IsEmeaCargoJournalWithinTolerance(amount float64, ceiling float64) bool {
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

