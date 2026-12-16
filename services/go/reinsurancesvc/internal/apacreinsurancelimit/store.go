// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceLimitByLimitNo returns every apac reinsurance limit matching the limit no.
func (s *Store) FindApacReinsuranceLimitByLimitNo(ctx context.Context, limitNo string) ([]ApacReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, line_count, effective_date, port_of_discharge, remarks
		FROM qnm.apac_reinsurance_limit WHERE limit_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceLimit
	for rows.Next() {
		var r ApacReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.LineCount, &r.EffectiveDate, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceLimitWithinLimit3 enriches apac reinsurance limit once the treaty year rolls over.
func IsApacReinsuranceLimitWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceLimitWithinAuthority3 approves apac reinsurance limit for the claims handler queue.
func IsApacReinsuranceLimitWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceLimitByLienFlag returns every apac reinsurance limit matching the lien flag.
func (s *Store) FindApacReinsuranceLimitByLienFlag(ctx context.Context, lienFlag bool) ([]ApacReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, line_count, effective_date, port_of_discharge, remarks
		FROM qnm.apac_reinsurance_limit WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceLimitByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceLimit
	for rows.Next() {
		var r ApacReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.LineCount, &r.EffectiveDate, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceLimitWithinAppetite2 reports on apac reinsurance limit for the nightly close.
func IsApacReinsuranceLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceLimitByPortOfDischarge returns every apac reinsurance limit matching the port of discharge.
func (s *Store) FindApacReinsuranceLimitByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, line_count, effective_date, port_of_discharge, remarks
		FROM qnm.apac_reinsurance_limit WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceLimitByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceLimit
	for rows.Next() {
		var r ApacReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.LineCount, &r.EffectiveDate, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

