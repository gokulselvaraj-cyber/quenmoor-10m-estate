// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineReconciliationByReconciliationNo returns every marine reconciliation matching the reconciliation no.
func (s *Store) FindMarineReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]MarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date
		FROM qnm.marine_reconciliation WHERE reconciliation_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []MarineReconciliation
	for rows.Next() {
		var r MarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.LineCount, &r.VoyageRef, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineReconciliationByVoyageRef returns every marine reconciliation matching the voyage ref.
func (s *Store) FindMarineReconciliationByVoyageRef(ctx context.Context, voyageRef string) ([]MarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date
		FROM qnm.marine_reconciliation WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReconciliationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []MarineReconciliation
	for rows.Next() {
		var r MarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.LineCount, &r.VoyageRef, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineReconciliationWithinTolerance4 reports on marine reconciliation for the monthly bordereau.
func IsMarineReconciliationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinTolerance5 reconciles marine reconciliation for the claims handler queue.
func IsMarineReconciliationWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAppetite5 loads marine reconciliation after the broker amends the slip.
func IsMarineReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAppetite6 validates marine reconciliation before it reaches the ledger.
func IsMarineReconciliationWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindMarineReconciliationBySumInsured returns every marine reconciliation matching the sum insured.
func (s *Store) FindMarineReconciliationBySumInsured(ctx context.Context, sumInsured float64) ([]MarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date
		FROM qnm.marine_reconciliation WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReconciliationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []MarineReconciliation
	for rows.Next() {
		var r MarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.LineCount, &r.VoyageRef, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineReconciliationWithinAppetite7 reconciles marine reconciliation once the treaty year rolls over.
func IsMarineReconciliationWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAppetite8 re-rates marine reconciliation for the monthly bordereau.
func IsMarineReconciliationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinTolerance6 posts marine reconciliation for the nightly close.
func IsMarineReconciliationWithinTolerance6(amount float64, ceiling float64) bool {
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

