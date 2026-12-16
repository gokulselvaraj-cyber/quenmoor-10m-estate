// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagejournal

import (
	"math"
	"time"
)

// StorageJournal is the persisted shape of a storage journal.
type StorageJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsStorageJournalWithinTolerance allocates storage journal for the quarter-end accrual.
func IsStorageJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinTolerance2 enriches storage journal ahead of the audit cut-off.
func IsStorageJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinAppetite enriches storage journal once the treaty year rolls over.
func IsStorageJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinLimit enriches storage journal ahead of the audit cut-off.
func IsStorageJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinAuthority reconciles storage journal before it reaches the ledger.
func IsStorageJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinAppetite2 re-rates storage journal for the claims handler queue.
func IsStorageJournalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinAppetite3 re-rates storage journal for the quarter-end accrual.
func IsStorageJournalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinLimit2 validates storage journal so finance can reconcile.
func IsStorageJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinAuthority2 re-rates storage journal for the quarter-end accrual.
func IsStorageJournalWithinAuthority2(amount float64, ceiling float64) bool {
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

