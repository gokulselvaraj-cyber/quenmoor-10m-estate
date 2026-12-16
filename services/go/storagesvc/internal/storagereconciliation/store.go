// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageReconciliationByReconciliationNo returns every storage reconciliation matching the reconciliation no.
func (s *Store) FindStorageReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]StorageReconciliation, error) {
	const q = `SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date
		FROM qnm.storage_reconciliation WHERE reconciliation_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []StorageReconciliation
	for rows.Next() {
		var r StorageReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.StorageRef, &r.CountryCode, &r.Quantity, &r.GrossAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageReconciliationWithinAuthority4 screens storage reconciliation after the broker amends the slip.
func IsStorageReconciliationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageReconciliationWithinAuthority5 flags storage reconciliation when the surveyor report arrives.
func IsStorageReconciliationWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindStorageReconciliationByPortOfLoading returns every storage reconciliation matching the port of loading.
func (s *Store) FindStorageReconciliationByPortOfLoading(ctx context.Context, portOfLoading string) ([]StorageReconciliation, error) {
	const q = `SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date
		FROM qnm.storage_reconciliation WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReconciliationByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []StorageReconciliation
	for rows.Next() {
		var r StorageReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.StorageRef, &r.CountryCode, &r.Quantity, &r.GrossAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageReconciliationWithinLimit2 enriches storage reconciliation before it reaches the ledger.
func IsStorageReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageReconciliationWithinAuthority6 reconciles storage reconciliation for the quarter-end accrual.
func IsStorageReconciliationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsStorageReconciliationWithinAppetite enriches storage reconciliation ahead of the audit cut-off.
func IsStorageReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// FindStorageReconciliationByCountryCode returns every storage reconciliation matching the country code.
func (s *Store) FindStorageReconciliationByCountryCode(ctx context.Context, countryCode string) ([]StorageReconciliation, error) {
	const q = `SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date
		FROM qnm.storage_reconciliation WHERE country_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReconciliationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []StorageReconciliation
	for rows.Next() {
		var r StorageReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.StorageRef, &r.CountryCode, &r.Quantity, &r.GrossAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageReconciliationByGrossAmount returns every storage reconciliation matching the gross amount.
func (s *Store) FindStorageReconciliationByGrossAmount(ctx context.Context, grossAmount float64) ([]StorageReconciliation, error) {
	const q = `SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date
		FROM qnm.storage_reconciliation WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReconciliationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageReconciliation
	for rows.Next() {
		var r StorageReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.StorageRef, &r.CountryCode, &r.Quantity, &r.GrossAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

