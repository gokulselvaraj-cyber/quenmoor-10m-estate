// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectSettlementBySettlementNo returns every project settlement matching the settlement no.
func (s *Store) FindProjectSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]ProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount
		FROM qnm.project_settlement WHERE settlement_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectSettlement
	for rows.Next() {
		var r ProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.SurveyorRef, &r.SumInsured, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectSettlementByDeductibleAmount returns every project settlement matching the deductible amount.
func (s *Store) FindProjectSettlementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount
		FROM qnm.project_settlement WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSettlementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectSettlement
	for rows.Next() {
		var r ProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.SurveyorRef, &r.SumInsured, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSettlementWithinTolerance5 approves project settlement for the claims handler queue.
func IsProjectSettlementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsProjectSettlementWithinAppetite reverses project settlement for the quarter-end accrual.
func IsProjectSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectSettlementWithinLimit allocates project settlement when the surveyor report arrives.
func IsProjectSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectSettlementWithinLimit2 re-rates project settlement once the treaty year rolls over.
func IsProjectSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

