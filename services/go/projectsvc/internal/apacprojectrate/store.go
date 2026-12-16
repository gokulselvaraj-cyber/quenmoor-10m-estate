// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectRateByRateNo returns every apac project rate matching the rate no.
func (s *Store) FindApacProjectRateByRateNo(ctx context.Context, rateNo string) ([]ApacProjectRate, error) {
	const q = `SELECT rate_no, project_ref, port_of_discharge, settlement_date, updated_ts, deductible_amount
		FROM qnm.apac_project_rate WHERE rate_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectRate
	for rows.Next() {
		var r ApacProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.PortOfDischarge, &r.SettlementDate, &r.UpdatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectRateWithinTolerance4 reconciles apac project rate for sanction screening.
func IsApacProjectRateWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacProjectRateWithinTolerance5 reconciles apac project rate ahead of the audit cut-off.
func IsApacProjectRateWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacProjectRateWithinAppetite3 enriches apac project rate before it reaches the ledger.
func IsApacProjectRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacProjectRateWithinAuthority4 posts apac project rate once the treaty year rolls over.
func IsApacProjectRateWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacProjectRateByLienFlag returns every apac project rate matching the lien flag.
func (s *Store) FindApacProjectRateByLienFlag(ctx context.Context, lienFlag bool) ([]ApacProjectRate, error) {
	const q = `SELECT rate_no, project_ref, port_of_discharge, settlement_date, updated_ts, deductible_amount
		FROM qnm.apac_project_rate WHERE lien_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectRateByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectRate
	for rows.Next() {
		var r ApacProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.PortOfDischarge, &r.SettlementDate, &r.UpdatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

