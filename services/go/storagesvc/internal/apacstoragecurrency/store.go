// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageCurrencyByCurrencyNo returns every apac storage currency matching the currency no.
func (s *Store) FindApacStorageCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]ApacStorageCurrency, error) {
	const q = `SELECT currency_no, storage_ref, created_by, deductible_amount, contact_email, surveyor_ref
		FROM qnm.apac_storage_currency WHERE currency_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageCurrency
	for rows.Next() {
		var r ApacStorageCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.StorageRef, &r.CreatedBy, &r.DeductibleAmount, &r.ContactEmail, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageCurrencyWithinTolerance5 validates apac storage currency for the claims handler queue.
func IsApacStorageCurrencyWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacStorageCurrencyWithinLimit3 loads apac storage currency for the quarter-end accrual.
func IsApacStorageCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacStorageCurrencyWithinAuthority allocates apac storage currency when the vessel changes flag.
func IsApacStorageCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageCurrencyWithinLimit4 validates apac storage currency so finance can reconcile.
func IsApacStorageCurrencyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacStorageCurrencyWithinLimit5 flags apac storage currency once the treaty year rolls over.
func IsApacStorageCurrencyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacStorageCurrencyWithinTolerance6 posts apac storage currency for the claims handler queue.
func IsApacStorageCurrencyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacStorageCurrencyWithinAuthority2 loads apac storage currency for the nightly close.
func IsApacStorageCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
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

