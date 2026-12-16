// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectSalvageBySalvageNo returns every project salvage matching the salvage no.
func (s *Store) FindProjectSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]ProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date
		FROM qnm.project_salvage WHERE salvage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectSalvage
	for rows.Next() {
		var r ProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.SumInsured, &r.Remarks, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectSalvageByStatusCode returns every project salvage matching the status code.
func (s *Store) FindProjectSalvageByStatusCode(ctx context.Context, statusCode string) ([]ProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date
		FROM qnm.project_salvage WHERE status_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSalvageByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectSalvage
	for rows.Next() {
		var r ProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.SumInsured, &r.Remarks, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSalvageWithinLimit5 recalculates project salvage once the treaty year rolls over.
func IsProjectSalvageWithinLimit5(amount float64, ceiling float64) bool {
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

// FindProjectSalvageByApprovedFlag returns every project salvage matching the approved flag.
func (s *Store) FindProjectSalvageByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date
		FROM qnm.project_salvage WHERE approved_flag = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSalvageByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectSalvage
	for rows.Next() {
		var r ProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.SumInsured, &r.Remarks, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSalvageWithinTolerance screens project salvage for the quarter-end accrual.
func IsProjectSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

