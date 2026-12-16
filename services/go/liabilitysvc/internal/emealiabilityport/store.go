// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityPortByPortNo returns every emea liability port matching the port no.
func (s *Store) FindEmeaLiabilityPortByPortNo(ctx context.Context, portNo string) ([]EmeaLiabilityPort, error) {
	const q = `SELECT port_no, liability_ref, deductible_amount, contact_email, peril_code, cancelled_flag
		FROM qnm.emea_liability_port WHERE port_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPort
	for rows.Next() {
		var r EmeaLiabilityPort
		if err := rows.Scan(&r.PortNo, &r.LiabilityRef, &r.DeductibleAmount, &r.ContactEmail, &r.PerilCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityPortWithinLimit2 loads emea liability port when the surveyor report arrives.
func IsEmeaLiabilityPortWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityPortByDeductibleAmount returns every emea liability port matching the deductible amount.
func (s *Store) FindEmeaLiabilityPortByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaLiabilityPort, error) {
	const q = `SELECT port_no, liability_ref, deductible_amount, contact_email, peril_code, cancelled_flag
		FROM qnm.emea_liability_port WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPortByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPort
	for rows.Next() {
		var r EmeaLiabilityPort
		if err := rows.Scan(&r.PortNo, &r.LiabilityRef, &r.DeductibleAmount, &r.ContactEmail, &r.PerilCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

