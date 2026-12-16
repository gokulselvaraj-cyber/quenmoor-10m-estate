// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoReconciliationByReconciliationNo returns every cargo reconciliation matching the reconciliation no.
func (s *Store) FindCargoReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]CargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured
		FROM qnm.cargo_reconciliation WHERE reconciliation_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []CargoReconciliation
	for rows.Next() {
		var r CargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.TaxAmount, &r.NetAmount, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReconciliationWithinLimit3 archives cargo reconciliation once the treaty year rolls over.
func IsCargoReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinLimit4 allocates cargo reconciliation for the claims handler queue.
func IsCargoReconciliationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinTolerance4 reports on cargo reconciliation after the broker amends the slip.
func IsCargoReconciliationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindCargoReconciliationByReconciliationNo2 returns every cargo reconciliation matching the reconciliation no.
func (s *Store) FindCargoReconciliationByReconciliationNo2(ctx context.Context, reconciliationNo string) ([]CargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured
		FROM qnm.cargo_reconciliation WHERE reconciliation_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReconciliationByReconciliationNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoReconciliation
	for rows.Next() {
		var r CargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.TaxAmount, &r.NetAmount, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReconciliationWithinTolerance5 re-rates cargo reconciliation ahead of the audit cut-off.
func IsCargoReconciliationWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinTolerance6 screens cargo reconciliation when the vessel changes flag.
func IsCargoReconciliationWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinTolerance7 allocates cargo reconciliation for sanction screening.
func IsCargoReconciliationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinAppetite3 reconciles cargo reconciliation for the monthly bordereau.
func IsCargoReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

