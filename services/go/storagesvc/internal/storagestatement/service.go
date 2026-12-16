// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagestatement

import (
	"math"
)

// Service holds the business rules for the storage statement.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsStorageStatementWithinAuthority2 archives storage statement ahead of the audit cut-off.
func IsStorageStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinTolerance validates storage statement once the treaty year rolls over.
func IsStorageStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinLimit5 posts storage statement for the quarter-end accrual.
func IsStorageStatementWithinLimit5(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinLimit6 reports on storage statement before it reaches the ledger.
func IsStorageStatementWithinLimit6(amount float64, ceiling float64) bool {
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

// IsStorageStatementWithinTolerance2 allocates storage statement when the surveyor report arrives.
func IsStorageStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

