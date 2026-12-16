// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreBinderByBinderNo returns every offshore binder matching the binder no.
func (s *Store) FindOffshoreBinderByBinderNo(ctx context.Context, binderNo string) ([]OffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge
		FROM qnm.offshore_binder WHERE binder_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBinder
	for rows.Next() {
		var r OffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.LineCount, &r.GrossWeightKg, &r.InsuredName, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreBinderWithinTolerance3 archives offshore binder before it reaches the ledger.
func IsOffshoreBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindOffshoreBinderByApprovedFlag returns every offshore binder matching the approved flag.
func (s *Store) FindOffshoreBinderByApprovedFlag(ctx context.Context, approvedFlag bool) ([]OffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge
		FROM qnm.offshore_binder WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBinderByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBinder
	for rows.Next() {
		var r OffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.LineCount, &r.GrossWeightKg, &r.InsuredName, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreBinderWithinLimit2 enriches offshore binder once the treaty year rolls over.
func IsOffshoreBinderWithinLimit2(amount float64, ceiling float64) bool {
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

