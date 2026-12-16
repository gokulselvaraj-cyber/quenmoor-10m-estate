// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreReconciliationByReconciliationNo returns every emea offshore reconciliation matching the reconciliation no.
func (s *Store) FindEmeaOffshoreReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, sum_insured, created_by, effective_date, gross_weight_kg
		FROM qnm.emea_offshore_reconciliation WHERE reconciliation_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReconciliation
	for rows.Next() {
		var r EmeaOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.SumInsured, &r.CreatedBy, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReconciliationBySumInsured returns every emea offshore reconciliation matching the sum insured.
func (s *Store) FindEmeaOffshoreReconciliationBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, sum_insured, created_by, effective_date, gross_weight_kg
		FROM qnm.emea_offshore_reconciliation WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReconciliationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReconciliation
	for rows.Next() {
		var r EmeaOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.SumInsured, &r.CreatedBy, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreReconciliationWithinAuthority3 reports on emea offshore reconciliation when the surveyor report arrives.
func IsEmeaOffshoreReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreReconciliationByTreatyRef returns every emea offshore reconciliation matching the treaty ref.
func (s *Store) FindEmeaOffshoreReconciliationByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, sum_insured, created_by, effective_date, gross_weight_kg
		FROM qnm.emea_offshore_reconciliation WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReconciliationByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReconciliation
	for rows.Next() {
		var r EmeaOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.SumInsured, &r.CreatedBy, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreReconciliationWithinTolerance2 screens emea offshore reconciliation once the treaty year rolls over.
func IsEmeaOffshoreReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReconciliationWithinTolerance3 posts emea offshore reconciliation so finance can reconcile.
func IsEmeaOffshoreReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReconciliationWithinTolerance4 reports on emea offshore reconciliation once the treaty year rolls over.
func IsEmeaOffshoreReconciliationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreReconciliationBySurveyorRef returns every emea offshore reconciliation matching the surveyor ref.
func (s *Store) FindEmeaOffshoreReconciliationBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, sum_insured, created_by, effective_date, gross_weight_kg
		FROM qnm.emea_offshore_reconciliation WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReconciliationBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReconciliation
	for rows.Next() {
		var r EmeaOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.SumInsured, &r.CreatedBy, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReconciliationByGrossWeightKg returns every emea offshore reconciliation matching the gross weight kg.
func (s *Store) FindEmeaOffshoreReconciliationByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, sum_insured, created_by, effective_date, gross_weight_kg
		FROM qnm.emea_offshore_reconciliation WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReconciliationByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReconciliation
	for rows.Next() {
		var r EmeaOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.SumInsured, &r.CreatedBy, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

