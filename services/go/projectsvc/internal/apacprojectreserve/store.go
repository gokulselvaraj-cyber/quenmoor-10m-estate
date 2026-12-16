// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectReserveByReserveNo returns every apac project reserve matching the reserve no.
func (s *Store) FindApacProjectReserveByReserveNo(ctx context.Context, reserveNo string) ([]ApacProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, deductible_amount, port_of_loading, line_count, insured_name
		FROM qnm.apac_project_reserve WHERE reserve_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectReserve
	for rows.Next() {
		var r ApacProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectReserveByCountryCode returns every apac project reserve matching the country code.
func (s *Store) FindApacProjectReserveByCountryCode(ctx context.Context, countryCode string) ([]ApacProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, deductible_amount, port_of_loading, line_count, insured_name
		FROM qnm.apac_project_reserve WHERE country_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectReserveByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectReserve
	for rows.Next() {
		var r ApacProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectReserveWithinLimit5 posts apac project reserve for the monthly bordereau.
func IsApacProjectReserveWithinLimit5(amount float64, ceiling float64) bool {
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

// FindApacProjectReserveByGrossAmount returns every apac project reserve matching the gross amount.
func (s *Store) FindApacProjectReserveByGrossAmount(ctx context.Context, grossAmount float64) ([]ApacProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, deductible_amount, port_of_loading, line_count, insured_name
		FROM qnm.apac_project_reserve WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectReserveByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectReserve
	for rows.Next() {
		var r ApacProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectReserveByApprovedFlag returns every apac project reserve matching the approved flag.
func (s *Store) FindApacProjectReserveByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, deductible_amount, port_of_loading, line_count, insured_name
		FROM qnm.apac_project_reserve WHERE approved_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectReserveByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectReserve
	for rows.Next() {
		var r ApacProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectReserveByRatePct returns every apac project reserve matching the rate pct.
func (s *Store) FindApacProjectReserveByRatePct(ctx context.Context, ratePct float64) ([]ApacProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, deductible_amount, port_of_loading, line_count, insured_name
		FROM qnm.apac_project_reserve WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectReserveByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectReserve
	for rows.Next() {
		var r ApacProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectReserveWithinLimit6 archives apac project reserve when the surveyor report arrives.
func IsApacProjectReserveWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacProjectReserveWithinAuthority recalculates apac project reserve for sanction screening.
func IsApacProjectReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacProjectReserveBySurveyorRef returns every apac project reserve matching the surveyor ref.
func (s *Store) FindApacProjectReserveBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, deductible_amount, port_of_loading, line_count, insured_name
		FROM qnm.apac_project_reserve WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectReserveBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectReserve
	for rows.Next() {
		var r ApacProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

