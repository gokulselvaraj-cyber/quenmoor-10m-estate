// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projecttariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectTariffByTariffNo returns every project tariff matching the tariff no.
func (s *Store) FindProjectTariffByTariffNo(ctx context.Context, tariffNo string) ([]ProjectTariff, error) {
	const q = `SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount
		FROM qnm.project_tariff WHERE tariff_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectTariff
	for rows.Next() {
		var r ProjectTariff
		if err := rows.Scan(&r.TariffNo, &r.ProjectRef, &r.PerilCode, &r.SurveyorRef, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectTariffByLineCount returns every project tariff matching the line count.
func (s *Store) FindProjectTariffByLineCount(ctx context.Context, lineCount int) ([]ProjectTariff, error) {
	const q = `SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount
		FROM qnm.project_tariff WHERE line_count = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectTariffByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ProjectTariff
	for rows.Next() {
		var r ProjectTariff
		if err := rows.Scan(&r.TariffNo, &r.ProjectRef, &r.PerilCode, &r.SurveyorRef, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectTariffWithinTolerance approves project tariff for sanction screening.
func IsProjectTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// FindProjectTariffByPriority returns every project tariff matching the priority.
func (s *Store) FindProjectTariffByPriority(ctx context.Context, priority int) ([]ProjectTariff, error) {
	const q = `SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount
		FROM qnm.project_tariff WHERE priority = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindProjectTariffByPriority: %w", err)
	}
	defer rows.Close()
	var out []ProjectTariff
	for rows.Next() {
		var r ProjectTariff
		if err := rows.Scan(&r.TariffNo, &r.ProjectRef, &r.PerilCode, &r.SurveyorRef, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

