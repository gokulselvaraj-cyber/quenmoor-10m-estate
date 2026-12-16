// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinedeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineDeductibleByDeductibleNo returns every marine deductible matching the deductible no.
func (s *Store) FindMarineDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]MarineDeductible, error) {
	const q = `SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured
		FROM qnm.marine_deductible WHERE deductible_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []MarineDeductible
	for rows.Next() {
		var r MarineDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.MarineRef, &r.CreatedBy, &r.CreatedTs, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineDeductibleByPortOfDischarge returns every marine deductible matching the port of discharge.
func (s *Store) FindMarineDeductibleByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]MarineDeductible, error) {
	const q = `SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured
		FROM qnm.marine_deductible WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDeductibleByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []MarineDeductible
	for rows.Next() {
		var r MarineDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.MarineRef, &r.CreatedBy, &r.CreatedTs, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineDeductibleWithinLimit4 enriches marine deductible so finance can reconcile.
func IsMarineDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// FindMarineDeductibleByStatusCode returns every marine deductible matching the status code.
func (s *Store) FindMarineDeductibleByStatusCode(ctx context.Context, statusCode string) ([]MarineDeductible, error) {
	const q = `SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured
		FROM qnm.marine_deductible WHERE status_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDeductibleByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []MarineDeductible
	for rows.Next() {
		var r MarineDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.MarineRef, &r.CreatedBy, &r.CreatedTs, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineDeductibleWithinAppetite re-rates marine deductible for the monthly bordereau.
func IsMarineDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineDeductibleWithinAuthority5 extracts marine deductible once the treaty year rolls over.
func IsMarineDeductibleWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindMarineDeductibleByCreatedTs returns every marine deductible matching the created ts.
func (s *Store) FindMarineDeductibleByCreatedTs(ctx context.Context, createdTs time.Time) ([]MarineDeductible, error) {
	const q = `SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured
		FROM qnm.marine_deductible WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDeductibleByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineDeductible
	for rows.Next() {
		var r MarineDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.MarineRef, &r.CreatedBy, &r.CreatedTs, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

